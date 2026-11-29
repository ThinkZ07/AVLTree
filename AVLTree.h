#pragma once
#include "AVL.h"
#include <memory>

template <typename KEY_TYPE>
class AVLTree {
public:
    AVLTree() = default;
    ~AVLTree() = default;

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    AVLTree(AVLTree&&) noexcept = default;
    AVLTree& operator=(AVLTree&&) noexcept = default;

    //插入：返回是否新插入
    bool insert(KEY_TYPE key) {
        return AVL<KEY_TYPE>::insert(root_, key);
    }

    //删除：返回是否成功
    bool pop(KEY_TYPE key) {
        return AVL<KEY_TYPE>::pop(root_, key);
    }

    //查找：返回是否成功
    bool search(KEY_TYPE key, std::vector<KEY_TYPE>* path = nullptr) const {
        return root_ && root_->search(key, path);
    }

    //判空
    bool empty() const { return !root_; }

    //中序遍历
    template <typename F>
    void inorder(F&& visit) const {
        if (root_) root_->inorder(std::forward<F>(visit));
    }

private:
    std::unique_ptr<AVL<KEY_TYPE>> root_;
};