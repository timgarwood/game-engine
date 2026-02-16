#include "binary-tree.h"
BinaryTreeNode::BinaryTreeNode(T value)
{
    this->value = value;
}

void BinaryTreeNode::AddLeft(BinaryTreeNode left)
{
    this->left = left;
}

void BinaryTreeNode::AddRight(BinaryTreeNode right)
{
    this->right = right;
}