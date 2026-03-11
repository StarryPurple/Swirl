# Swirl 

Swirl 是一个仿照 CMU 15-445/645 设计的数据库管理系统，其设计目标在于让学生跟随引导学习 C++ 并发相关内容，自主设计并实现一个简单的数据库存储系统。

本工程目标在辅助 ACM 班数据结构课程的文件存储系统大作业，完成一个 B+ Tree 类型的数据库存储系统。

（我不是很懂 policy 相关，日后可能会修改相关内容）

我希望本工程没有中文字符...之后改全英文。

## 依赖

- CMake ≥ 3.15
- 支持 C++20 的编译器（如 g++ 10+ / clang++ 12+）
> 模板里用到了 smart pointers (C++11), optional (C++17), concept (C++20) 等其他 modern C++ 相关技术。你也可能希望使用 module (C++20), operator<=> (C++20) 等特性整理代码。放心，我们的 OJ 支持 C++20。
- GoogleTest
> 毕竟 OJ 不支持并发，我们会用本地测试来验证你写的代码可以正确投入应用。你可以自己使用 GoogleTest 使用下发测试与自己编写的测试进行检测。

## 本地化内容

### 版本问题

CMU 15-445/645 作为一个久负盛名的课程配套项目，其用一个仓库维护了自 2019 Fall 开始的一大堆版本，仓库体积极大不说还有一点前置安装问题与兼容性问题（比如 Discord 论坛上好像能看到一个推荐用 revert 解决的问题）。我们终归不属于 CMU，与其等待他们修仓库（与 Gradescope），不如根据自身需求自己本地化一个，利用（当年没有的） C++20 相关内容让向后兼容性更好维护。

~~啊真的要向后兼容吗？兼容块状链表的话某种意义上是向“前”兼容啊~~

### 实现内容区别

BusTub 那边像是 DiskManager（调用 `std::fstream` 操作文件）等接口都已经完全写好了，但我们这边没有。我们鼓励大家独立做出自己的设计。

有些接口的命名我们会做出调整。有些函数我们可能会删除，毕竟用不到。

### 并发开关

本项目提供一个总编译开关 `SWIRL_DISABLE_CONCURRENCY`，用于控制是否禁用并发特性（例如，未启用时将 `swirl::mutex` 映射为真实 `std::mutex` 这种并发有效实现，而启用时映射为无效并发的零开销空锁实现）。如未定义该宏，默认视为允许使用并发特性。

> 这个并发开关只是为了微小的效率优化而设置。如果你不在意，你仍然可以直接使用 `std::mutex`, `std::future` 等标准库实现。

在 `concurrency/` 模块中已有重定义：`mutex`, `shared_mutex`, `thread`, `future`, `promise`, `atomic<T>`, `condition_variable`, `packaged_task` 等，并由 `SWIRL_DISABLE_CONCURRENCY` 控制其是否为空实现。
同时简单重命名了 `std::lock_guard`, `std::unique_lock`, `std::shared_lock`, `std::scoped_lock`，将其纳入本地命名空间生态。
在 `memory/` 模块中集中重定义并管理 `unique_ptr`, `shared_ptr`, `weak_ptr` 等智能指针的包装或替代实现，并与并发开关联动（例如在禁用并发时使用更轻量的非并发版本）。

同时，额外定义有 `Channel` 类，也一样根据并发开关有两种版本。*非并发版本实现应当由你完成*

> 如果你希望使用其他并发相关工具（如 `std::lock`, `std::condition_variable_any`, `std::shared_future`, `std::recursive_mutex` 等）或上述类型的其他接口，可以自行使用 / 自行重定义。

你可以在自己的 CMake/编译脚本中：
- 对 OJ 使用的可执行文件 target 添加 `SWIRL_DISABLE_CONCURRENCY` 以启用单线程优化（是的，你不用在向 ACMOJ 提交时临时修改什么）；
- 对本地测试 target 则不额外添加，以考察多线程运行正确性。如果你需要自行添加/修改编译对象，请自行斟酌该编译选项相关内容。
 
> 其实即使不开单线程优化向 ACMOJ 交上去也没有什么问题，只是 OJ 会屏蔽线程创建（可能？我不懂）让你的代码重归单线程版本。

> 空并发锁并没有检测多次获取锁 / 死锁 / 未回收线程问题...但你知道的，这个没关系。

### 正确性测试

首先，你需要测试非并发部分正确性，这部分 ACMOJ 的测试可以胜任。你需要通过 ACMOJ 的（各个）BPT 测试。

然后，你需要测试并发部分正确性。这部分我们采用 gtest 进行测试。我们会下发一部分测试（包含在模板里），也会留少部分非公开测试在 CR 时当场验证（会吗）。为了得到并发 bonus 的分数，你需要通过 TicketSystem 测试，以及并发测试的公开与非公开测试点。

### 额外要求

鉴于本学期的数据结构教学要求，我们禁止使用一些数据结构，名单如下： `std::list`, `std::stack`, `std::vector`, `std::queue`, `std::deque`, `std::priority_queue`, `std::map`, `std::set`, `std::unordered_map`, `std::unordered_set`, `std::multimap`, `std::multiset`, `std::unordered_multimap`, `std::unordered_multiset`。

同时，我们还封禁 `algorithm` 标准库。如果你需要 `std::sort` 等方法，请自行实现。

> 如果你实在闲着无聊的话可以实现并发安全（甚至是无锁）的数据结构。但总感觉这种经验不会有派上用处的一天？

### 代码风格

本工程模板使用的是两空格缩进，左大括号不换行，for, while 与 if 后面不加空格，类型修饰符靠近类型一侧（`int& i` 而非 `int &i`）等风格，可能与你使用的不同。如果你不喜欢，市面上应该有一些方便的 C++ 代码格式化工具（formatter）供你使用，如 clang-formatter。你可以获取模板后对全仓库用一次 formatter 将其转化为你的习惯。如果你打算给模板仓库提交 PR，请使用 formatter 将代码转换为模板仓库的代码风格后再提交。

如果希望更加自动化：可以了解 pre-commit 技术与 Github Actions 功能。

> 关于蛇形函数命名风格...好吧，这个是模板贡献者个人对其的喜好。这个问题 formatter 解决不了，如果你真的有意见的话还请手动修改。

> 原版的 CMU 15-445/645 工程将 format 也作为了一个考察点，其下发了一个 build target 可以进行代码格式化。不符合规范（如不允许连续定义 `int left = 1, right = 2;`，必须分开写 `int left = 1; int right = 2;`，非空大括号语句块不能写在单行等）的代码，评测系统会拒绝对正确性评分；我们这里不做要求。

有些 formatter/IDE 在检测到某行包含注释 `NOLINT` 字样时会放弃对该行的检测。如果你真的很想在某行保留特殊写法，可以使用。