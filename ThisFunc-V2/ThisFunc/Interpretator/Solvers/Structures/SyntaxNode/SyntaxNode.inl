#include "SyntaxNode.h"

#include <stack>
#include <queue>


namespace Solvers
{
    inline SyntaxNode* copyNode(SyntaxNode* root)
    {
        if (!root)
            return nullptr;

        SyntaxNode* result = new SyntaxNode();
        result->data = root->data->getClone();
        for (SyntaxNode* child : root->children)
        {
            SyntaxNode* copyChild = copyNode(child);
            result->children.push_back(copyChild);
        }

        return result;
    }

    inline SyntaxNode* moveNode(SyntaxNode*& root)
    {
        SyntaxNode* temp = root;
        root = nullptr;
        return temp;
    }

    inline void clearNode(SyntaxNode* root)
    {
        if (!root)
            return;

        for (SyntaxNode* child : root->children) {
            clearNode(child);
        }

        delete root->data;
        delete root;
    }


    inline size_t heightNode(SyntaxNode* root)
    {
        if (!root) {
            return 0;
        }

        size_t height = 1;
        for (SyntaxNode* child : root->children) {
            height = std::max(height, heightNode(child));
        }

        return height;
    }

    template<typename Function>
    inline void DFSNode(SyntaxNode* root, Function function)
    {
        if (!root)
            return false;

        std::stack<SyntaxNode*> stack;
        stack.push(root);

        while (!stack.empty())
        {
            SyntaxNode* current = stack.top();
            stack.pop();

            function(current);

            for (std::vector<SyntaxNode*>::reverse_iterator it = current->children.rbegin(); it != current->children.rend(); it++)
            {
                stack.push(*it);
            }
        }
    }

    template<typename Function>
    inline void DFSLevelNode(SyntaxNode* root, Function function)
    {
        if (!root)
            return;

        std::stack<SyntaxNode*> stack;
        std::stack<size_t> levelStack;

        stack.push(root);
        levelStack.push(0);

        while (!stack.empty())
        {
            SyntaxNode* current = stack.top();
            stack.pop();

            size_t level = levelStack.top();
            levelStack.pop();

            function(current, level);

            for (std::vector<SyntaxNode*>::reverse_iterator it = current->children.rbegin(); it != current->children.rend(); it++) 
            {
                stack.push(*it);
                levelStack.push(level + 1);
            }
        }
    }

    template<typename Function>
    inline void BFSNode(SyntaxNode* root, Function function)
    {
        if (!root)
            return;

        std::queue<SyntaxNode*> queue;
        queue.push(root);

        while (!queue.empty())
        {
            SyntaxNode* current = queue.front();
            queue.pop();

            function(current);

            for (SyntaxNode* child : current->children)
            {
                queue.push(child);
            }
        }
    }

    template<typename Function>
    inline void BFSLevelNode(SyntaxNode* root, Function function)
    {
        if (!root)
            return;

        std::queue<SyntaxNode*> queue;
        std::queue<size_t> levelQueue;

        queue.push(root);
        levelQueue.push(0);

        while (!queue.empty())
        {
            SyntaxNode* current = queue.front();
            queue.pop();

            size_t level = levelQueue.front();
            levelQueue.pop();

            function(current, level);

            for (SyntaxNode* child : current->children)
            {
                queue.push(child);
                levelQueue.push(level + 1);
            }
        }
    }

    template<typename Function>
    inline Solvers::SyntaxNode* findNode(SyntaxNode* root, Function function)
    {
        if (!root) return nullptr;
        if (function(root)) return root;

        SyntaxNode* found = nullptr;
        for (SyntaxNode* child : root->children) {

            found = findNode(child, function);
            if (found) {
                return found;
            }
        }

        return nullptr;
    }
}



