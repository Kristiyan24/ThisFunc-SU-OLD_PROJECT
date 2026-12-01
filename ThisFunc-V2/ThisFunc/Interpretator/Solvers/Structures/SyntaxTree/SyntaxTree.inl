#include "SyntaxTree.h"
namespace Solvers
{
    inline SyntaxTree::SyntaxTree(SyntaxNode* otherRoot) : root(otherRoot)
    {

    }

    inline void SyntaxTree::getVariables(std::vector<Variable*>& variables)
    {
        BFS([&](SyntaxNode* node) {
            Expression* data = node->data;
            if (Variable* variable = dynamic_cast<Variable*>(data)) {
                variables.push_back(variable);
            }
        });
    }

    inline void SyntaxTree::getFunctions(std::vector<Function*>& functions)
    {
        BFS([&](SyntaxNode* node) {
            Expression* data = node->data;
            if (Function* function = dynamic_cast<Function*>(data)) {
                functions.push_back(function);
            }
        });
    }

    template<typename Function>
    inline void SyntaxTree::BFS(Function function)
    {
        BFSNode(root, function);
    }

    template<typename Function>
    inline void SyntaxTree::DFS(Function function)
    {
        DFSNode(root, function);
    }

    template<typename Function>
    inline SyntaxNode* SyntaxTree::findNode(Function function)
    {
        return findNode(root, function);
    }

    inline std::ostream& operator<<(std::ostream& os, SyntaxTree const& otherTree)
    {
        printText(otherTree, os);
        return os;
    }
    
    inline void Solvers::cleanTree(SyntaxTree& tree)
    {
        clearNode(tree.root);
    }
    
    inline SyntaxTree* copyTree(SyntaxTree* tree)
    {
        return (!tree) ? nullptr : copyTree(*tree);
    }

    inline SyntaxTree* Solvers::copyTree(SyntaxTree const& tree)
    {
        SyntaxNode* root = copyNode(tree.root);
        return new SyntaxTree(root);
    }

    inline SyntaxTree* moveTree(SyntaxTree* tree)
    {
        return (!tree) ? nullptr : moveTree(*tree);
    }

    inline SyntaxTree* Solvers::moveTree(SyntaxTree& tree)
    {
        SyntaxNode* root = moveNode(tree.root);
        return new SyntaxTree(root);
    }

    inline void cleanTree(SyntaxTree* tree)
    {
        if (tree) {
            cleanTree(*tree);
        }
    }

    inline SyntaxNode* getRoot(SyntaxTree* tree)
    {
        return (!tree) ? nullptr : getRoot(*tree);
    }

    inline SyntaxNode* Solvers::getRoot(SyntaxTree const& tree)
    {
        return tree.root;
    }

    inline void printText(SyntaxTree const& tree, std::ostream& os)
    {
        SyntaxNode* root = tree.root;
        Expression* expression = root->data;
        if (!root || !expression) {
            return;
        }
        
        if(Data* data = dynamic_cast<Data*>(expression))
        {
            os << *data;
        }
        else if(Variable* variable = dynamic_cast<Variable*>(expression))
        {
            os << *variable;
        }
        else if (Function* function = dynamic_cast<Function*>(expression))
        {
            std::string name = function->getTrigger();
            os << name << "(";
            size_t count = root->children.size();
            for (size_t i = 0; i < count; i++)
            {
                SyntaxNode* child = root->children[i];
                SyntaxTree childTree(child);
                printText(childTree, os);
                if (i + 1 < count) {
                    os << ", ";
                }
            }
            os << ")";
        }
        else
        {
            os << "Not Recognized Expression" << std::endl;
        }
    }
}
