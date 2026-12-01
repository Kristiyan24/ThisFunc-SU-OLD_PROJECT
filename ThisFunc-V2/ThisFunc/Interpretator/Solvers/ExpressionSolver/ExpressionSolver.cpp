#include "ExpressionSolver.h"
#include "../../Functions/Functions.h"
#include "../Structures/Structures.h"

#ifdef _DEBUG
	#include "../../Debuger/Debuger.h"
#endif

namespace Solvers
{
	using namespace Functions;


	ExpressionSolver::ExpressionSolver(SyntaxTree* otherTree) : tree(otherTree), steps(0)
	{

	}

	Expression* ExpressionSolver::getResult()
	{
		#ifdef _DEBUG

		static size_t spaces = 0;
		if (dynamic_cast<Function*>(tree->root->data))
		{
			Debuger& debuger = Debuger::getInstance();
			debuger.setSpaces(spaces);
			debuger << std::endl;
			debuger << "##########[Expression Solver]##########" << std::endl;
			debuger << "Calculation:" << std::endl;
			debuger << *tree << std::endl;
			spaces += 6;
		}
		#endif

		Expression* result = getTreeResult(tree);
		steps = 0;

		#ifdef _DEBUG
		if (dynamic_cast<Function*>(tree->root->data))
		{
			spaces -= 6;
			Debuger& debuger = Debuger::getInstance();
			debuger.setSpaces(spaces);
			debuger << "Result:" << std::endl;
			debuger << *result << std::endl;
			debuger << "#######################################" << std::endl;
			debuger << std::endl;
		}
		#endif

		return result;
	}

	Expression* ExpressionSolver::getTreeResult(SyntaxTree* currTree)
	{
		SyntaxNode* root = getRoot(*currTree);
		Expression* expression = root->data;
		Expression* result = expression->getResult(currTree);
		return result;
	}
}
