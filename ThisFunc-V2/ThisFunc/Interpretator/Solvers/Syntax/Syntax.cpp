#include "Syntax.h"
#include "../Utils/Utils.h"

namespace Solvers
{
	using namespace Core;
	using namespace DataTypes;
	using namespace Exceptions;
	using namespace Utils;

	namespace Syntax
	{
		SyntaxNode* getNumber(char*& text)
		{
			std::string data;
			readString(text, data, [](char symbol) -> bool {
				return isdigit(symbol) || symbol == '.' || symbol == '-';
			});

			SyntaxNode* node = new SyntaxNode();
			node->data = new Number(std::stod(data));
			return node;
		}

		SyntaxNode* getVariable(char*& text)
		{
			if (*text++ != '#')
				throw SolverException("Incorect variable definitition!!!");

			std::string name;
			readString(text, name, [&](char symbol) {
				return std::isdigit(symbol);
			});

			if (name.empty())
				throw SolverException("Variable must have number!!!");

			size_t number = 0;
			for (char symbol : name) {
				number = number * 10 + (symbol - '0');
			}

			SyntaxNode* node = new SyntaxNode();
			node->data = new Variable(number);
			return node;
		}
	}
}