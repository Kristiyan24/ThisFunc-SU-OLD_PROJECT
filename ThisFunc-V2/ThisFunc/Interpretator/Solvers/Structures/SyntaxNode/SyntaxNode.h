#ifndef __SYNTAX_NODE_H_
#define __SYNTAX_NODE_H_

#include <stack>
#include <queue>
#include <string>

#include "../../Core/Core.h"

namespace Solvers
{
    using Expression = Core::Expression;

    struct SyntaxNode
    {
        Expression* data = nullptr;
        std::vector<SyntaxNode*> children;
    };

    void clearNode(SyntaxNode* root);
    SyntaxNode* copyNode(SyntaxNode* root);
    SyntaxNode* moveNode(SyntaxNode*& root);
    
    size_t heightNode(SyntaxNode* root);
    
    template<typename Function>
    void BFSNode(SyntaxNode* root, Function function);

    template<typename Function>
    void BFSLevelNode(SyntaxNode* root, Function function);

    template<typename Function>
    void DFSNode(SyntaxNode* root, Function function);

    template<typename Function>
    void DFSLevelNode(SyntaxNode* root, Function function);

    template<typename Function>
    SyntaxNode* findNode(SyntaxNode* root, Function function);

}

#include "SyntaxNode.inl"

#endif 