#ifndef __SYNTAX_H_
#define __SYNTAX_H_

#include "../Structures/Structures.h"

namespace Solvers
{
	namespace Syntax
	{
		SyntaxNode* getNumber(char*& text);
		SyntaxNode* getVariable(char*& text);
	}
}

#endif