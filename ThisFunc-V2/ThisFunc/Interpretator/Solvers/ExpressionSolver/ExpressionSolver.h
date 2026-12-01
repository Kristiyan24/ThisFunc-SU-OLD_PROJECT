#ifndef __EXPRESSION_SOLVER_H_
#define __EXPRESSION_SOLVER_H_

#include "../../Core/Core.h"
#include "../../DataTypes/DataTypes.h"
#include "../../Exceptions/Exceptions.h"
#include "../Structures/Structures.h"

namespace Solvers
{
	using namespace Core;
	using namespace DataTypes;
	using namespace Exceptions;

	class ExpressionSolver
	{
	public:
		ExpressionSolver(SyntaxTree* otherTree);
		ExpressionSolver(ExpressionSolver const& otherSolver) = default;
		ExpressionSolver(ExpressionSolver&& otherSolver) noexcept = default;

		ExpressionSolver& operator=(ExpressionSolver const& otherSolver) = default;
		ExpressionSolver& operator=(ExpressionSolver&& otherSolver) noexcept = default;
		~ExpressionSolver() noexcept = default;

		Expression* getResult();

	protected:
		Expression* getTreeResult(SyntaxTree* currTree);
		
	private:
		size_t steps;
		SyntaxTree* tree;
	};
}

#endif