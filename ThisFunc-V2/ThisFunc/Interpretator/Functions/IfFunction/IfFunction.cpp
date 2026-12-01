#include "IfFunction.h"
#include "../../Solvers/Structures/Structures.h"
#include "../../Solvers/ExpressionSolver/ExpressionSolver.h"

#ifdef _DEBUG
    #include "../../Debuger/Debuger.h"
#endif

namespace Functions
{
    using ExpressionSolver = Solvers::ExpressionSolver;

    std::string IfFunction::getName() const
    {
        return "IfFunction";
    }

    std::string IfFunction::getTrigger() const
    {
        return "if";
    }

    IfFunction* IfFunction::getClone() const
    {
        return new IfFunction(*this);
    }

    Result* IfFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 3)
        {
            throw FunctionException("IfFunction requires tree arguments!!!");
        }

        Number* test = dynamic_cast<Number*>(arguments[0]);
        if (!test) {
            throw FunctionException("IfFunction can not be calculated because argument <test> is not a number!!!");
        }
        size_t index = (*test != 0) ? 1 : 2;
        Expression* result = arguments[index];
        return result->getClone();
    }
    
    Expression* IfFunction::getResult(SyntaxTree* tree) const
    {
        SyntaxNode* root = getRoot(*tree);
        SyntaxTree testTree(root->children[0]);

        Expression* testResult = ExpressionSolver(&testTree).getResult();
        Number* test = dynamic_cast<Number*>(testResult);
        if (!test) {
            delete testResult;
            throw FunctionException("IfFunction can not be calculated because argument <test> is not a number!!!");
        }

        size_t index = (*test != 0) ? 1 : 2;
        SyntaxTree resultTree(root->children[index]);
        Data* result = (Number*)ExpressionSolver(&resultTree).getResult();
        return result;
    }
}