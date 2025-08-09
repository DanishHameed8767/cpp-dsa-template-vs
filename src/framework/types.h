#pragma once
#include <optional>
#include <queue>
#include <vector>

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr)
    {
    }
};

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr)
    {
    }
};

inline ListNode *buildList(const std::vector<int> &a)
{
    ListNode dummy(0), *t = &dummy;
    for (int v : a)
    {
        t->next = new ListNode(v);
        t = t->next;
    }
    return dummy.next;
}
inline std::vector<int> listToVector(ListNode *head)
{
    std::vector<int> out;
    for (; head; head = head->next)
        out.push_back(head->val);
    return out;
}
inline void freeList(ListNode *head)
{
    while (head)
    {
        auto n = head->next;
        delete head;
        head = n;
    }
}

inline TreeNode *buildTree(const std::vector<std::optional<int>> &level)
{
    if (level.empty() || !level[0].has_value())
        return nullptr;
    std::vector<TreeNode *> nodes(level.size(), nullptr);
    for (size_t i = 0; i < level.size(); ++i)
        if (level[i].has_value())
            nodes[i] = new TreeNode(*level[i]);
    for (size_t i = 0, j = 1; j < level.size(); ++i)
    {
        if (!nodes[i])
            continue;
        if (j < level.size())
            nodes[i]->left = nodes[j++];
        if (j < level.size())
            nodes[i]->right = nodes[j++];
    }
    return nodes[0];
}
inline void freeTree(TreeNode *root)
{
    if (!root)
        return;
    std::queue<TreeNode *> q;
    q.push(root);
    while (!q.empty())
    {
        auto n = q.front();
        q.pop();
        if (n->left)
            q.push(n->left);
        if (n->right)
            q.push(n->right);
        delete n;
    }
}
