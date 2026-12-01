#include "Function.h"
#include "../../Solvers/Structures/SyntaxTree/SyntaxTree.h"
#include "../../Solvers/ExpressionSolver/ExpressionSolver.h"
#include "../../Solvers/ExpressionSolver/ExpressionSolver.h"

#ifdef _DEBUG
#include "../../Debuger/Debuger.h"
#endif


namespace Core
{
    using ExpressionSolver = Solvers::ExpressionSolver;
    using InterpretatorException = Exceptions::InterpretatorException;

    std::string Function::exprType() const
    {
        return "Function";
    }

    Expression* Function::getResult(SyntaxTree* tree) const
    {
        SyntaxNode* root = getRoot(tree);
        std::vector<Expression*> arguments;

        try
        {
            for (SyntaxNode* child : root->children)
            {
                SyntaxTree childTree(child);
                Expression* argument = ExpressionSolver(&childTree).getResult();
                arguments.push_back(argument);
            }
        }
        catch (InterpretatorException const& exception)
        {
            for (Expression* arg : arguments) {
                delete arg;
            }
            throw exception;
        }

        Expression* result = getResult(arguments);

        for(Expression* arg : arguments) {
            delete arg;
        }

        return result;
    }
    
    void Function::output(std::ostream& out) const
    {
        out << getTrigger();
    }
}