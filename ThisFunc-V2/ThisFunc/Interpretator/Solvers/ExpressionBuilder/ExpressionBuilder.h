#ifndef __EXPRESSION_BUILDER_H_
#define __EXPRESSION_BUILDER_H_

#include <sstream>

#include "../../Core/Core.h"
#include "../../DataTypes/DataTypes.h"
#include "../../Functions/Functions.h"
#include "../../Exceptions/Exceptions.h"
#include "../Managers/FunctionManager.h"
#include "../Structures/Structures.h"

namespace Solvers
{
	using namespace Core;
	using namespace DataTypes;
	using namespace Functions;
	using namespace Exceptions;

	class ExpressionBuilder
	{
	public:
		ExpressionBuilder(FunctionManager* functionManager);
		ExpressionBuilder(ExpressionBuilder const& otherBuilder) = default;
		ExpressionBuilder(ExpressionBuilder&& otherBuilder) noexcept = default;
		~ExpressionBuilder() noexcept = default;

		ExpressionBuilder& operator=(ExpressionBuilder const& otherExpressionBuilder) = default;
		ExpressionBuilder& operator=(ExpressionBuilder&& otherExpressionBuilder) noexcept = default;

		SyntaxNode* getExpression(char*& text);
		SyntaxNode* getFunctionData(char*& text);
		SyntaxNode* getFunctionCall(char*& text, Function* function);

		SyntaxTree* build(std::string const& line);

	private:
		FunctionManager* functionManager;
		size_t steps;
	};
}

#endif 