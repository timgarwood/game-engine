#ifndef _BINARY_TREE_H
#define _BINARY_TREE_H

template <class T>
class BinaryTreeNode
{
public:
    BinaryTreeNode(BinaryTreeNode *parent, T value);

    void AddLeft(BinaryTreeNode *left);
    void AddRight(BinaryTreeNode *right);

private:
    T value;
    BinaryTreeNode *parent;
    BinaryTreeNode *left;
    BinaryTreeNode *right;
};

#endif