#ifndef __DECLARATION_BUILDER_H_
#define __DECLARATION_BUILDER_H_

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

	class DeclarationBuilder
	{
	public:
		DeclarationBuilder(FunctionManager* functionManager);
		DeclarationBuilder(DeclarationBuilder const& otherBuilder) = default;
		DeclarationBuilder(DeclarationBuilder&& otherBuilder) noexcept = default;
		~DeclarationBuilder() noexcept = default;

		DeclarationBuilder& operator=(DeclarationBuilder const& otherBuilder) = default;
		DeclarationBuilder& operator=(DeclarationBuilder&& otherBuilder) noexcept = default;

		SyntaxNode* getExpression(char*& text, Declaration* declaration);
		SyntaxNode* getFunctionData(char*& text, Declaration* declaration);
		SyntaxNode* getFunctionCall(char*& text, Declaration* declaration, Function* function);



		void declare(std::string const& line);

	private:
		size_t steps;
		FunctionManager* functionManager;
	};
}


#endif 