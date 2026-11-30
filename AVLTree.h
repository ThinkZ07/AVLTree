#pragma once
#include "AVL.h"

template <typename KEY_TYPE, typename Compare = std::less<KEY_TYPE>>
class AVLTree {
public:
    AVLTree() = default;
    explicit AVLTree(Compare comp) : comp_(std::move(comp)) {}
    ~AVLTree() = default;

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    AVLTree(AVLTree&&) noexcept = default;
    AVLTree& operator=(AVLTree&&) noexcept = default;

    //插入：返回是否新插入
    bool insert(KEY_TYPE key) {
        return AVL<KEY_TYPE, Compare>::insert(root_, key, comp_);
    }

    //删除：返回是否成功
    bool pop(KEY_TYPE key) {
        return AVL<KEY_TYPE, Compare>::pop(root_, key, comp_);
    }

    //查找：返回是否成功
    bool search(const KEY_TYPE& key, std::vector<KEY_TYPE>* path = nullptr) const {
        if (!root_) {
            if (path) path->clear();
            return false;
        }
        return root_->search(key, comp_, path);
    }

    //判空
    bool empty() const { return !root_; }

    //getSize
    std::size_t size() const {
        return root_ ? root_->size() : 0;
    }

    //清空
    void clear() {
        root_.reset();
    }

    // 只读访问根
    const AVL<KEY_TYPE, Compare>* root() const { return root_.get(); }

    //中序遍历
    template <typename F>
    void inorder(F&& visit) const {
        if (root_) root_->inorder(std::forward<F>(visit));
    }

private:
    std::unique_ptr<AVL<KEY_TYPE, Compare>> root_;
    Compare comp_;
};