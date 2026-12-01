#include "ExpressionBuilder.h"
#include "../Syntax/Syntax.h"
#include "../Utils/Utils.h"

#ifdef _DEBUG
	#include "../../Debuger/Debuger.h"
#endif

namespace Solvers
{
	using namespace Syntax;
	using namespace Utils;
	using namespace DataTypes;

	ExpressionBuilder::ExpressionBuilder(Solvers::FunctionManager* functionManager) : functionManager(functionManager), steps(0)
	{
		if (!functionManager)
		{
			throw InterpretatorException("ExpressionBuilder can not be created without FunctionManager!!!");
		}
	}
	
	SyntaxNode* ExpressionBuilder::getExpression(char*& text)
	{
		if (*text == '#')
		{
			throw SolverException("Can not calculate because there is a variable!!!");
		}
		if (isdigit(*text) || (*text) == '-') {
			return getNumber(text);
		}
		else if (isalpha(*text))
		{
			return getFunctionData(text);
		}
		else
		{
			throw SolverException("This is not expression!!!");
		}
	}

	SyntaxNode* ExpressionBuilder::getFunctionData(char*& text)
	{
		std::string name;
		readString(text, name, [](char symbol) -> bool {
			return isalpha(symbol) || isdigit(symbol) || symbol == '_';
		});

		Function* function = functionManager->get(name)->getClone();
		skipSpaces(text);

		if (*(text++) != '(')
		{
			text--;
			SyntaxNode* node = new SyntaxNode();
			node->data = new FunctionData(function);
			return node;
		}

		return getFunctionCall(text, function);
	}

	Solvers::SyntaxNode* Solvers::ExpressionBuilder::getFunctionCall(char*& text, Function* function)
	{
		SyntaxNode* node = nullptr;
		try
		{
			node = new SyntaxNode();
			node->data = function;

			do
			{
				skipSpaces(text);
				if (*text && *text != ')') {
					SyntaxNode* argument = getExpression(text);
					node->children.push_back(argument);
				}
				skipSpaces(text);

			} while (*text++ == ',');

			if (*(--text) != ')')
				throw SolverException("Calling a function without close brace!!!");

			text++;
		}
		catch (std::exception const& exception)
		{
			clearNode(node);
			throw exception;
		}

		steps++;

		#ifdef _DEBUG
		Debuger& debuger = Debuger::getInstance();
		debuger << std::endl;
		debuger << "Step" << " " << steps << ":" << std::endl;
		debuger << SyntaxTree(node) << std::endl;
		debuger << std::endl;
		#endif

		return node;
	}

	Solvers::SyntaxTree* Solvers::ExpressionBuilder::build(std::string const& line)
	{
		char* input = (char*)line.c_str();

		#ifdef _DEBUG
		Debuger& debuger = Debuger::getInstance();
		debuger << std::endl;
		debuger << "##########[Expression Builder]##########" << std::endl;
		debuger << "Building: " << std::endl;
		debuger << line << std::endl;
		#endif

		SyntaxNode* expression = getExpression(input);
		SyntaxTree* result = new SyntaxTree(expression);

		#ifdef _DEBUG
		debuger << "Result:" << std::endl;
		debuger << *result << std::endl;
		debuger << "#######################################" << std::endl;
		debuger << std::endl;
		#endif

		return result;
	}
}