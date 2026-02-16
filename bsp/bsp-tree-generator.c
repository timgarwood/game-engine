#include "bsp-tree-generator.h"
#include "binary-tree.h"
#include <random>
#include <time.h>
#include <stdlib.h>

using namespace std;

static void bsp_generateNode(BinaryTreeNode<Line2D> *cur)
{
}

void bsp_generateTree(vector<Line2D> lines)
{
    srand(time(NULL));

    int i = rand() % lines.size();

    Line2D start = lines[i];

    BinaryTreeNode<Line2D> *root = new BinaryTreeNode<Line2D>(NULL, start);

    bsp_generateNode(root);
}