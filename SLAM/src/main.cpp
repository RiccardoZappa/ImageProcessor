#include <cstdint>
#include <cassert> 
#include <iostream>
#include <array>
#include <algorithm>
#include <vector> 
#include <memory> 
#include <queue>
#include <stack> 

struct Order {
    int64_t id;
    int64_t price;
    Order(int64_t i, int64_t p) : id(i), price(p) {}
};

struct TreeNode
{
    int val;
    std::unique_ptr<TreeNode> leftChild, rightChild;
    explicit TreeNode(int v) : val(v) {}
};

void depthFirstSearch(const TreeNode* root)
{
    if (!root.get()) return;

    //here i place operation that will do the node first and then the child
    depthFirstSearch(root->leftChild);

    // here we will go until the last left child, do operation and then go back to the root
    depthFirstSearch(root->rightChild);

    //here we will go most left , then up to a level then right and so on
}


int main() {

    auto node = std::make_unique<TreeNode>(1);
    node->leftChild = std::make_unique<TreeNode>(2);
    node->rightChild = std::make_unique<TreeNode>(3);


    return 0;
}


std::vector<int> breadthFirstSearch(const TreeNode* root)
{
    std::vector<int> output;
    if (!root) return output;

    std::queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty())
    {
        auto curr = q.front();
        q.pop();
        output.push_back( curr->val);
        if (!curr->leftChild) q.push(curr->leftChild.get());
        if(!curr->rightChild) q.push(curr->rightChild.get());
    }
    return output;
}


using Graph = std::vector<std::vector<int>>;


void bfs (const Graph& graph, int src)
{
    std::vector<int> dist (graph.size(), -1);
    std::queue<int> q;

    q.push(src);
    dist[src] = 0;

    while(!q.empty())
    {
        auto curr = q.front();
        q.pop();
        for (int node : graph[curr])
        {
            if (dist[node] != -1) continue;
            dist[node] = dist[curr] + 1;
            q.push(node);
        }
    }
}




std::vector<int> dfs (const Graph& graph, int src)
{
    std::vector<bool> seen(graph.size(), false);
    std::vector<int> order;
    std::stack<int> s;
    s.push(src);

    while(!s.empty())
    {
        int curr = s.top();
        s.pop();
        if (seen[curr]) continue;
        seen[curr] = true;
        order.push_back(curr);
        for (int node : graph[curr])
        {
            if (!seen[node])
            {
                s.push(node);
            }
        }
    }
    return order;
}
