# 设计选择

### 1. concept (C++20)

There are two styles of reusing previously written logics.

```cpp
// 1. Dynamic inheritance
// Traditional. Reliable. LGTM.
class Replacer {
public:
  virtual std::optional<frame_id_t> evict() = 0;
};

class ArcReplacer: public Replacer {
public:
  std::optional<frame_id_t> evict() { /* ... */ }
};

class test(Replacer *r) {
  auto frame_id = r->evict();
}

class BufferPoolManager {
  Replacer* replacer_;
}

// You can eliminate vtable cost by applying CRTP.
```

```cpp
// 2. Static combination
// Feels Rusty.
template <typename R>
concept Replacer = requires(R r) {
    { r.evict() } -> std::same_as<std::optional<frame_id_t>>;
};

class ArcReplacer {
public:
    std::optional<frame_id_t> evict() { /* ... */ }
};

template <Replacer R>
void test_replacer(R& r) {
    auto frame_id = r.evict();
}

template <Replacer R>
class BufferPoolManager {
    R replacer_; // Forget virtual tables.
};
```

Which one do you prefer?

### 2. NewType

In defining `page_id_t` and `frame_id_t`, we use wrappers instead of naive typedefs:
```cpp
struct page_id_t { std::uint32_t data; }
struct frame_id_t { std::uint8_t data; }

void remove_page(page_id_t page_id) { /* ... */ }

bool something() {
  frame_id_t frame_id = replacer.evict().get();
  // The following line will cause compilation error.
  remove_page(frame_id);
}
```

If we simply write
```cpp
using page_id_t = std::uint32_t;
using frame_id_t = std::uint8_t;

void remove_page(page_id_t page_id) { /* ... */}

bool something() {
  frame_id_t frame_id;
  remove_page(frame_id); // Will pass compilation.
}
```
Some unwanted implicit typecast will pass compilation. 

This wrapping strategy is called "newtype".

### 3. Layouts

When data layout is important (size-restricted or alignment-required, like interfacing with disk files), use a self-explaining data type like `std::uint8_t`, `std::int64_t`, `std::type` instead of `std::size_t`, `char`, `unsigned long`.

Maybe you've heard that, the mainstream operating system manages (caches) the data in 4KB-sized chunks.
So you might consider using an exactly 4KB `BufferPage`, and pass 4096 to the size parameter of `std::fstream::read/write`... Or is that true?

Since version 2025-Fall, BusTub refactored `BUSTUB_PAGE_SIZE` from 4096 to 8192. We accept this change too and
sets `kBufferPageSize` to 8192.

Can you explain the reason? Are you for or against it?

### 4. Generic, Specialization and Instantiation

> Maybe you've known about this in BlockedList.

If you are used to detach the definitions (.cpp) from the declarations (.h), you might meet some weird problems writing template functions/classes:
```cpp
// example.h
template <typename T>
void aaa();
template <typename K, typename V>
struct Table {
  void bbb();
};
```
```cpp
// example.cpp
#include "example.h"
template <typename T>
void aaa() {}
template <typename K, typename V>
void Table<K, V>::bbb() {}
```
```cpp
// main.cpp
#include "example.h"
int main() {
  aaa<int>(); // link failure
  Table<int, char>{}.bbb(); // link failure
}
```
You'll find that the compiler accepts the project, but the linker rejects:
```
CMakeFiles/main.dir/main.cpp.o: in function `main':
... (.text+0x1c): undefined reference to `void aaa<int>()'
... (.text+0x28): undefined reference to `Table<int, char>::bbb()'
```

The instanization of C++ generics is a lazy process, which happens at an early phase of compiling (so SFINAE works) and before linking. The generics themselves can lead to infinite possiblities, so the compiler only summons code for ***full*** instanizations, otherwise the generation progress will go infinite. Non-generic functions (including `main` function) will always be considered, and for those generics, only those whose parameter types / constants are all assigned (either explicitly or implicitly / recursively, either in calls or just in explicit instanizations) will be considered. (Personlly I call these "fully instanizable definitions")

Normally each .cpp file is a compilation unit, which relates to one translation unit (TU) after preprocessing (those #include, #pragma, #ifndef, #define things). In this example, the TU of `main.cpp` only witnesses declarations from `example.hpp`. It does not witness the definitions from `example.cpp`. Meanwhile, the TU of `example.cpp` witnesses the declarations and definitions. Yet, since no fully instanizable definitions tried to use these functions, `example.cpp.o`, the object this TU summons, does not instanize code for it. So that in the linking phase, when the object file `main.cpp.o` wants the definition of functions and asked `example.cpp.o` for them, the latter fails to provide them.

So we must inform the compiler to summon code for these functions. Here are some approaches.

Approach 1: Let main.cpp witness the definition.
```cpp
// example.hpp
template <typename T>
void aaa();
template <typename K, typename V>
struct Table {
  void bbb();
}；

template <typename T>
void aaa() {} // defined (used) here
template <typename K, typename V>
void Table<K, V>::bbb() {} // defined here
```
```cpp
// main.cpp
#include "example.hpp"
int main() {
  aaa<int>();
  Table<int, char>{}.bbb();
}
```

Speaking of this, it's still possible to detach the definitions from the header file:

```cpp
// example.h
template <typename T>
void aaa();
template <typename K, typename V>
struct Table {
  void bbb();
};
#include "example.ipp" // to let main.cpp see the instantiation (or partial specializations).
```
```cpp
// example.ipp
#include "example.h" // to see the declarations.
template <typename T>
void aaa() {}
template <typename K, typename V>
void Table<K, V>::bbb() {}
```
```cpp
// main.cpp
#include "example.hpp"
int main() {
  aaa<int>();
  Table<int, char>{}.bbb();
}
```
This pattern is accepted by Boost library.

Approach 2: Full specialization.
```cpp
/*
Full specialization.
No template argument is left, so the lazy generation process do not work. It's a clearly-defined function which shall be added to .o files.
*/
// example.cpp
#include "example.h"
template <> void aaa<int>() {}
template <> void Table<int, char>::bbb() {}
```
(If you still only write declaration at full specialization, the generation process still refuses to work.)

Approach 3: Implicit instanization.
```cpp
// example.h
template <typename T>
void aaa();
template <typename K, typename V>
void Table<K, V>::bbb();
```
```cpp
// example.cpp
#include "example.h"
template <typename T>
void aaa() {}
template <typename K, typename V>
void Table<K, V>::bbb() {}

void usage() {
  aaa<int>(); // use it in this translation unit and implicitly asks compiler to instanize it.
  Table<int, int>{}.bbb(); // the same.
}

template <class T, class U>
void template_usage() {
  Table<int, char>{}.bbb();
  Table<T, U>{}.bbb();
} // still, as not used, template_usage is not in example.cpp.o.
// and naturally, Table<int, char>{}.bbb() is not used, and its code needn't to be generated.
```
```cpp
// main.cpp
#include "example.h"
int main() {
  aaa<int>(); // pass.
  Table<int, int>{}.bbb(); // pass.
  Table<int, char>{}.bbb(); // link failure.
}
```

Approach 4: Explicit instanization.
```cpp
// example.h
template <typename T, typename U>
void ccc();
```
```cpp
// example.cpp
// Explicively force compiler to instanize it.
template void ccc<int, float>();
```
```cpp
// main.cpp
#include "example.h"
int main() {
  ccc<int, float>(); // pass.
  // ccc<int, int>(); // link failure.
}
```

You can controll and limit the instanizations with this approach. Take this example from BusTub:
```cpp
// b_plus_tree.h
template <typename K, typename V, typename Compare>
class BPlusTree { /* ... */ };
```
```cpp
// b_plus_tree.cpp
#include "b_plus_tree.h"
// Explicively force compiler to instanize it.
template class BPlusTree<GenericKey<8>, RID, GenericComparator<8>>;
```
```cpp
// b_plus_tree_insert_test.cpp
#include "b_plus_tree.h"
void test() {
  /* ... */
  BPlusTree<GenericKey<8>, RID, GenericComparator<8>> tree("foo_pk", page_id, bpm, comparator, 2, 3);
  // The next line will cause link failure.
  BPlusTree<int, int, std::less<int>> tr2(/* ... */);
}
```

Speaking of specialization, there's another concept called partial specialization.
```cpp
// example.h
template <typename T, typename U>
void aaa();

template <typename K, typename V>
struct Table { void bbb(); };

// Partial specialization of classes
template <typename K>
struct Table<K, char> { void ccc(); }
```
```cpp
// example.cpp
// Partial specialization of functions
template <typename T>
void aaa<T, int>() {}

// Partial specialization of class methods...?
template <typename V>
void Table<int, V>::bbb() {}

template <typename K>
void Table<K, char>::ccc() {}
```
```cpp
// main.cpp
#include "example.h"
int main() {
  aaa<char, int>();
  Table<int, int>{}.bbb();
  Table<int, char>{}.bbb();
  Table<int, char>{}.ccc();
  Table<char, char>{}.ccc();
  Table<char, char>{}.ccc();
}
```
Can you tell which definitions and calls can pass compilation? Which of them can be successfully linked?

### 5. Project structure

(Not implemented yet)

- `.hpp` (header only)
- `.hpp` + `.cpp`
- `.hpp` + `.ipp`
- `.hpp` + `.cpp` + `.ipp`

`Swirl/{include/,src/}`

`include/swirl/{details/, xxx.hpp}`

`include/project-name/xxx` / `extern/third-party-project/xxx` / `usr/bin/installation/xxx`:
No matter this projects is used as a single project / external module / installation, it can be called with `"project_name/xxx"` without conflicts.

Modules (C++20) v.s. CMake