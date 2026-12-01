#ifndef __SOLVING_TREE_H_
#define __SOLVING_TREE_H_

#include "../../Core/Core.h"
#include "../../DataTypes/DataTypes.h"
#include "../SyntaxNode/SyntaxNode.h"

namespace Solvers
{
    using namespace Core;
    using namespace DataTypes;
       
    class SyntaxTree
    {
    public:
        friend class ExpressionSolver;
        friend class ExpressionBuilder;

        SyntaxTree(SyntaxNode* otherRoot);
        SyntaxTree(SyntaxTree const& otherTree) = default;
        SyntaxTree(SyntaxTree&& otherTree) noexcept = default;
        ~SyntaxTree() noexcept = default;

        SyntaxTree& operator=(SyntaxTree const& otherTree) = default;
        SyntaxTree& operator=(SyntaxTree&& otherTree) noexcept = default;

        friend std::ostream& operator<<(std::ostream& os, SyntaxTree const& otherTree);

        template<typename Function>
        void BFS(Function function);

        template<typename Function>
        void DFS(Function function);

        template<typename Function>
        SyntaxNode* findNode(Function function);
        
        void getVariables(std::vector<Variable*>& variables);

        void getFunctions(std::vector<Function*>& variables);

        friend SyntaxNode* getRoot(SyntaxTree* tree);
        friend SyntaxNode* getRoot(SyntaxTree const& tree);
        friend SyntaxTree* copyTree(SyntaxTree* tree);
        friend SyntaxTree* copyTree(SyntaxTree const& tree);
        friend SyntaxTree* moveTree(SyntaxTree* tree);
        friend SyntaxTree* moveTree(SyntaxTree& tree);
        friend void cleanTree(SyntaxTree* tree);
        friend void cleanTree(SyntaxTree& tree);

        friend void printText(SyntaxTree const& tree, std::ostream& os);

    private:
        SyntaxNode* root;
    };
}

#include "SyntaxTree.inl"

#endif