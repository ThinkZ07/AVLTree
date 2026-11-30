#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <algorithm>
#include <cstddef>

template <typename KEY_TYPE, typename Compare = std::less<KEY_TYPE>>
class AVL {
public:
    KEY_TYPE key;
    int heightValue() const { return height; }
    int balanceFactor() const { return bf; }
    AVL* left() const { return lchild.get(); }
    AVL* right() const { return rchild.get(); }

    AVL(KEY_TYPE key)
        : key(key), height(1), bf(0), size_(1),
        lchild(nullptr), rchild(nullptr) { }

    static bool insert(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp);
    static bool pop(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp);
    bool search(const KEY_TYPE& key, const Compare& comp, std::vector<KEY_TYPE>* path = nullptr) const;
    size_t size() const { return size_; }
    template <typename F>
    void inorder(F&& visit) const;

private:
	int height;
	int bf;
    std::size_t size_;
    std::unique_ptr<AVL> lchild;
    std::unique_ptr<AVL> rchild;

    void update();
    static void LLRotate(std::unique_ptr<AVL>& slot);
    static void RRRotate(std::unique_ptr<AVL>& slot);
    static void LRRotate(std::unique_ptr<AVL>& slot);
    static void RLRotate(std::unique_ptr<AVL>& slot);
    static void rebalance(std::unique_ptr<AVL>& slot);
};

template <typename KEY_TYPE, typename Compare>
int getHeight(const AVL<KEY_TYPE, Compare>* node) {
    return node ? node->heightValue() : 0;
}

//更新节点高度和平衡因子
template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::update() {
    height = std::max(getHeight(lchild.get()), getHeight(rchild.get())) + 1;
    bf = getHeight(lchild.get()) - getHeight(rchild.get());
    size_ = 1 + (lchild ? lchild->size_ : 0) + (rchild ? rchild->size_ : 0);
}

/*  LL失衡：右旋
           k1
          /  \                      k2
         k2   P                    /  \
        /  \           =>         Q   k1
       Q    M                    /   /  \
      /                         N   M    P
     N
*/
template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::LLRotate(std::unique_ptr<AVL>& slot) {
    auto k2 = std::move(slot->lchild);      //k1左孩子所有权交给k2
    slot->lchild = std::move(k2->rchild);   //k2右孩子成为k1左孩子
    k2->rchild = std::move(slot);           //k1成为k2的右孩子
    slot = std::move(k2);

    slot->rchild->update();
    slot->update();
}

/*  RR失衡：左旋
          k1
         /  \                       k2
        P   k2                     /  \
           /  \        =>         k1   M
          Q    M                 /  \   \
                \               P    Q   N
                 N
*/
template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::RRRotate(std::unique_ptr<AVL>& slot) {
    auto k2 = std::move(slot->rchild);
    slot->rchild = std::move(k2->lchild);
    k2->lchild = std::move(slot);
    slot = std::move(k2);

    slot->lchild->update();
    slot->update();
}

/*  LR失衡：左旋左孩子，右旋父节点
          k1                k1
         /  \              /  \                 k3
        k2   P            k3   P               /  \
       /  \       =>     /          =>        k2  k1
      Q   k3            K2                   /  \   \
         /             /  \                 Q   M    P
        M             Q    M
*/
template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::LRRotate(std::unique_ptr<AVL>& slot) {
    slot->lchild->RRRotate(slot->lchild);
    LLRotate(slot);
}

/*  RL失衡：右旋右孩子，左旋父节点
          k1                k1
         /  \              /  \                 k3
        P   k2    =>      P   k3    =>         /  \
           /  \                 \             k1   k2
          k3   Q                k2           /    /  \
            \                  /  \         P    M    Q
             M                M    Q
*/
template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::RLRotate(std::unique_ptr<AVL>& slot) {
    slot->rchild->LLRotate(slot->rchild);
    RRRotate(slot);
}

template <typename KEY_TYPE, typename Compare>
void AVL<KEY_TYPE, Compare>::rebalance(std::unique_ptr<AVL>& slot) {
    if (!slot) return;
    slot->update();

    if (slot->bf > 1) {
        if (slot->lchild->bf >= 0) {
            LLRotate(slot);
        }
        else {
            LRRotate(slot);
        }
    }
    else if (slot->bf < -1) {
        if (slot->rchild->bf <= 0) {
            RRRotate(slot);
        }
        else {
            RLRotate(slot);
        }
    }
}

template <typename KEY_TYPE, typename Compare>
bool AVL<KEY_TYPE, Compare>::insert(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp) {
    if (!slot) {
        slot = std::make_unique<AVL>(key);
        return true;
    }

    bool inserted = false;
    if (comp(slot->key, key)) {
        inserted = insert(slot->rchild, key, comp);
    }
    else if (comp(key, slot->key)) {
        inserted = insert(slot->lchild, key, comp);
    }
    else {  //重复元素插入失败
        return false;
    }

    if (!inserted) return false;
    rebalance(slot);
    return true;
}

template <typename KEY_TYPE, typename Compare>
bool AVL<KEY_TYPE, Compare>::pop(std::unique_ptr<AVL>& slot, KEY_TYPE key, Compare& comp) {
    if (!slot) {
        return false;
    }

    bool popped = false;
    if (comp(slot->key, key)) {
        popped = pop(slot->rchild, key, comp);
    }
    else if (comp(key, slot->key)) {
        popped = pop(slot->lchild, key, comp);
    }
    else {  //找到删除位置
        if (!slot->lchild || !slot->rchild) {   //有0或1个孩子
            std::unique_ptr<AVL> child = slot->lchild ?
                std::move(slot->lchild) : std::move(slot->rchild);
            slot = std::move(child);
        }
        else {  //有两个孩子，取右孩子最小元素代替
            AVL* minNode = slot->rchild.get();
            while (minNode->lchild) minNode = minNode->lchild.get();
            KEY_TYPE successorKey = minNode->key;
            slot->key = successorKey;
            pop(slot->rchild, successorKey, comp);
        }
        popped = true;
    }

    if (!popped) return false;  //删除元素不存在
    rebalance(slot);
    return true;
}

template <typename KEY_TYPE, typename Compare>
bool AVL<KEY_TYPE, Compare>::search(const KEY_TYPE& key, const Compare& comp, std::vector<KEY_TYPE>* path) const {
    if (path) path->clear();
    const AVL* p = this;
    while (p) {
        if (path) path->push_back(p->key);
        if (comp(key, p->key))      p = p->lchild.get();
        else if (comp(p->key, key)) p = p->rchild.get();
        else return true;
    }
    return false;
}

template <typename KEY_TYPE, typename Compare>
template <typename F>
void AVL<KEY_TYPE, Compare>::inorder(F&& visit) const {
    if (lchild) lchild->inorder(visit);
    visit(*this);
    if (rchild) rchild->inorder(visit);
}