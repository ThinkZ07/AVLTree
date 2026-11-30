# AVL 动态查找表

![C++](https://img.shields.io/badge/C%2B%2B-14%2B-00599C?logo=cplusplus&logoColor=white)
![Header Only](https://img.shields.io/badge/header--only-yes-2ea44f)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)

基于 C++ 模板、仅头文件的 **AVL 平衡二叉搜索树**（动态查找表）实现。插入、删除、查找均为 O(log n)，支持自定义比较器，节点用 `std::unique_ptr` 管理，无手动 `new` / `delete`，不依赖任何第三方库。

## 特性

- **模板化 + 自定义比较器**：`AVLTree<KEY_TYPE, Compare = std::less<KEY_TYPE>>`。换成 `std::greater` 就是降序树，也可以给自己的类型传一套比较规则。
- **仅头文件**：根目录下两个头文件即全部实现，零依赖。
- **RAII 所有权**：节点之间用 `std::unique_ptr` 连接，无裸指针、无手动内存管理。
- **O(1) 节点计数**：每个节点缓存子树节点数，`size()` 无需遍历整棵树。
- **完整的四种旋转**：LL、RR、LR、RL 失衡均已实现。
- **自动平衡**：插入、删除后沿路径回溯，重算高度与平衡因子，必要时旋转。
- **只读根访问**：`root()` 返回根节点指针，可直接观察高度、平衡因子与子树大小。
- **可记录查找路径**：`search()` 可顺带输出从根到目标节点的访问路径。
- **升序遍历**：`inorder()` 按比较器顺序回调访问者（默认 `std::less` 即升序）。
- **无 parent 指针**：旋转直接替换“槽位”上的 `unique_ptr`，不需要父指针。

## 目录结构

```text
AVL-DynamicSearchTable/
├─ AVLTree.h   # 对外接口：AVLTree<KEY_TYPE, Compare>
├─ AVL.h       # 节点与平衡逻辑：AVL<KEY_TYPE, Compare>
├─ .gitignore
└─ README.md
```

仓库只收录这两个头文件，不含示例程序与工程文件；下文的示例代码可直接贴进你自己的 `.cpp`。

## 快速开始

### 环境要求

- C++14 或更高（示例已在 `g++ -std=c++14 -Wall -Wextra -pedantic` 下编译运行通过）
- 无第三方依赖，包含标准库即可

### 集成到你的工程

1. 把 `AVLTree.h` 与 `AVL.h` 拷入工程目录，或把所在目录加入头文件搜索路径（Visual Studio 中为 `附加包含目录`）。
2. 包含头文件：

```cpp
#include "AVLTree.h"
```

`AVLTree.h` 已包含 `AVL.h`，只需要包含前者；全部实现都在头文件中，无需编译或链接任何 `.cpp`。

### 基本用法

把下面的代码保存为 `main.cpp`，与两个头文件放在同一目录：

```cpp
#include "AVLTree.h"
#include <iostream>
#include <vector>

int main() {
    AVLTree<int> tree;
    std::cout << "空树 size: " << tree.size() << "，根指针: " << (tree.root() ? "非空" : "空") << "\n";

    for (int key : {5, 3, 8, 1, 4, 7, 9, 2, 6}) {
        tree.insert(key);
    }
    std::cout << "重复插入 5: " << (tree.insert(5) ? "成功" : "失败") << "\n";

    std::cout << "中序遍历: ";
    tree.inorder([](const AVL<int>& node) { std::cout << node.key << " "; });
    std::cout << "| size: " << tree.size() << "\n";

    const AVL<int>* root = tree.root();
    std::cout << "根: " << root->key
              << "，高: " << root->heightValue()
              << "，平衡因子: " << root->balanceFactor() << "\n";

    std::vector<int> path;
    if (tree.search(6, &path)) {
        std::cout << "查找路径: ";
        for (int key : path) std::cout << key << " ";
        std::cout << "\n";
    }

    tree.pop(5);
    std::cout << "删除 5 后: ";
    tree.inorder([](const AVL<int>& node) { std::cout << node.key << " "; });
    std::cout << "| size: " << tree.size() << "\n";

    tree.clear();
    std::cout << "clear 后: size=" << tree.size() << "，空=" << tree.empty() << "\n";
}
```

输出：

```text
空树 size: 0，根指针: 空
重复插入 5: 失败
中序遍历: 1 2 3 4 5 6 7 8 9 | size: 9
根: 5，高: 4，平衡因子: 0
查找路径: 5 8 7 6
删除 5 后: 1 2 3 4 6 7 8 9 | size: 8
clear 后: size=0，空=1
```

编译并运行：

```bash
g++ -std=c++14 main.cpp -o avl_demo
./avl_demo
```

### 自定义比较器

```cpp
#include "AVLTree.h"
#include <functional>
#include <iostream>
#include <string>

struct Item {
    int id;
    std::string name;
};

struct ById {
    bool operator()(const Item& a, const Item& b) const { return a.id < b.id; }
};

int main() {
    // 降序：把默认的 std::less 换成 std::greater
    AVLTree<int, std::greater<int>> desc;
    for (int key : {3, 1, 4, 1, 5}) {
        desc.insert(key);
    }
    std::cout << "降序: ";
    desc.inorder([](const auto& node) { std::cout << node.key << " "; });
    std::cout << "| size: " << desc.size() << "\n";

    // 自定义键类型：只按 id 比较
    AVLTree<Item, ById> items;
    items.insert({2, "banana"});
    items.insert({1, "apple"});
    items.insert({3, "cherry"});
    std::cout << "按 id 升序: ";
    items.inorder([](const auto& node) { std::cout << node.key.id << " "; });
    std::cout << "\n";
}
```

输出：

```text
降序: 5 4 3 1 | size: 4
按 id 升序: 1 2 3
```

需要带状态的比较器时，用 `explicit AVLTree(Compare comp)` 构造，比较器会以值的形式保存在树里。

## API

### `AVLTree<KEY_TYPE, Compare>`

| 成员 | 说明 |
| --- | --- |
| `AVLTree()` | 默认构造，比较器默认构造 |
| `explicit AVLTree(Compare comp)` | 指定比较器 |
| `bool insert(KEY_TYPE key)` | 插入关键字；已存在（按比较器判等）时返回 `false`，树保持不变 |
| `bool pop(KEY_TYPE key)` | 删除关键字；不存在时返回 `false`。命名沿用 `pop`，语义是“弹出指定关键字” |
| `bool search(const KEY_TYPE& key, std::vector<KEY_TYPE>* path = nullptr) const` | 查找；找到返回 `true`。`path` 非空时，依次写入从根到目标节点的关键字（含目标本身） |
| `bool empty() const` | 是否为空树 |
| `std::size_t size() const` | 节点个数，O(1) |
| `void clear()` | 清空所有节点 |
| `const AVL<KEY_TYPE, Compare>* root() const` | 根节点指针；空树为 `nullptr` |
| `template <typename F> void inorder(F&& visit) const` | 按比较器顺序遍历，`visit` 依次收到 `const AVL<KEY_TYPE, Compare>&` |
| 拷贝构造 / 拷贝赋值 | 已 `delete`，避免隐式深拷贝 |
| 移动构造 / 移动赋值 | 默认实现，`noexcept` |

### `AVL<KEY_TYPE, Compare>`（节点）

`AVL` 是内部节点类型，公开是为了让遍历回调与 `root()` 能读到节点信息，一般只需使用 `AVLTree`。

| 成员 | 说明 |
| --- | --- |
| `KEY_TYPE key` | 节点关键字（公开，供遍历时读取） |
| `int heightValue() const` | 子树高度：叶子为 1，空树为 0 |
| `int balanceFactor() const` | 平衡因子 = 左子树高 − 右子树高 |
| `std::size_t size() const` | 以本节点为根的子树节点数 |
| `AVL* left() const` / `AVL* right() const` | 左、右孩子（只读观察） |
| `bool search(const KEY_TYPE& key, const Compare& comp, std::vector<KEY_TYPE>* path = nullptr) const` | 以当前节点为根查找 |
| `static bool insert(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp)` | 在指定槽位插入（实现细节） |
| `static bool pop(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp)` | 在指定槽位删除（实现细节） |
| `template <typename F> void inorder(F&& visit) const` | 以当前节点为根遍历 |

## 平衡策略

平衡因子 `bf = 左子树高 − 右子树高`，`|bf| > 1` 即失衡：

| 情形 | 判定条件 | 处理 |
| --- | --- | --- |
| LL | `bf > 1` 且左孩子 `bf >= 0` | 对当前节点右旋 |
| LR | `bf > 1` 且左孩子 `bf < 0` | 先对左孩子左旋，再对当前节点右旋 |
| RR | `bf < -1` 且右孩子 `bf <= 0` | 对当前节点左旋 |
| RL | `bf < -1` 且右孩子 `bf > 0` | 先对右孩子右旋，再对当前节点左旋 |

## 复杂度

| 操作 | 时间复杂度 | 空间 |
| --- | --- | --- |
| `insert` | O(log n) | 递归栈 O(log n) |
| `pop` | O(log n) | 递归栈 O(log n) |
| `search` | O(log n)（迭代实现） | O(1)，记录路径时 O(log n) |
| `size` | O(1) | 节点缓存子树大小 |
| `empty` / `root` | O(1) | — |
| `clear` | O(n) | 逐个析构节点，递归栈 O(log n) |
| `inorder` | O(n) | 递归栈 O(log n) |
| 整体存储 | — | O(n) |

## 实现要点

1. **旋转即“换根”**：旋转函数的参数是 `std::unique_ptr<AVL>& slot` —— 父节点中指向自己的那个指针。旋转完成后直接让 `slot` 指向新根，因此不需要 `parent` 指针，也没有裸指针的二次释放风险。
2. **高度、平衡因子与子树大小都在 `update()` 里重算**：每层先由左右孩子重新计算高度、`bf` 和 `size_`，再判断是否需要旋转。旋转代码因此不必关心 `bf` 的精确变化，正确性更容易保证。
3. **`size()` 是 O(1)**：每个节点维护 `size_ = 1 + 左子树大小 + 右子树大小`，增删时沿路径更新，查询时直接取根的值。
4. **删除双孩子节点用中序后继**：取右子树最小节点（中序后继）的 key 覆盖当前节点，再递归删除该后继，避免复杂的指针重排。
5. **插入重复 key 立即返回**：不修改树，因此也不需要回溯旋转。
6. **查找为迭代实现**：顺路把经过的节点写入 `path`，适合教学演示或调试时观察树形。
7. **比较器以值保存**：树里存一份 `Compare`，插入、删除、查找都通过它判断先后与相等；`comp(a, b)` 与 `comp(b, a)` 都不成立即视为同一个 key。

## 使用注意与已知限制

- **不支持重复关键字**：等价由比较器判定，重复插入返回 `false`，保留先插入的那个。
- **`KEY_TYPE` 与比较器**：默认比较器 `std::less<KEY_TYPE>` 需要 `operator<`；其他类型或排序规则需自行传入 `Compare`。比较器会被存进树里，因此需要可拷贝 / 可移动。
- **暂无迭代器**：遍历只能用 `inorder()` 回调；需要按序逐个访问时要自己写访问者。
- **`root()` 的 const 约束不向下传递**：它返回 `const AVL*`，但节点的 `left()` / `right()` 仍返回非 `const` 指针，不要借它们修改树结构。
- **非线程安全**：并发读写需要调用方自行加锁。
- **`insert` / `pop` 为递归实现**：栈深与树高同阶，AVL 保证为 O(log n)。
- **`AVL` 的静态 `insert` / `pop` 要求传入 `unique_ptr&` 槽位**：属于实现细节，不建议在外部直接调用。

## 后续计划

- [x] `size()` / `clear()`
- [x] 自定义比较器
- [x] 只读的 `root()` 访问
- [ ] 迭代器
- [ ] 树形打印（可视化结构）
- [ ] CMake 构建与单元测试

## 许可证

本项目暂未声明开源许可证（All rights reserved）。如希望复用，请先联系作者。
