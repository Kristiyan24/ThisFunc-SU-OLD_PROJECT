#include "DeclarationBuilder.h"
#include "../Syntax/Syntax.h"
#include "../Utils/Utils.h"

#ifdef _DEBUG
#include "../../Debuger/Debuger.h"
#endif

namespace Solvers
{
	using namespace Utils;
	using namespace Syntax;

	DeclarationBuilder::DeclarationBuilder(Solvers::FunctionManager* functionManager) : functionManager(functionManager), steps(0)
	{
		if (!functionManager)
		{
			throw InterpretatorException("ExpressionBuilder can not be created without FunctionManager!!!");
		}
	}

	SyntaxNode* DeclarationBuilder::getExpression(char*& text, Declaration* declaration)
	{
		if (*text == '#') {
			return getVariable(text);
		}
		else if (isdigit(*text)) {
			return getNumber(text);
		}
		else if (isalpha(*text))
		{
			return getFunctionData(text, declaration);
		}
		else
		{
			throw SolverException("This is not expression!!!");
		}
	}


	SyntaxNode* DeclarationBuilder::getFunctionCall(char*& text, Declaration* declaration, Function* function)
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
					SyntaxNode* argument = getExpression(text, declaration);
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

	SyntaxNode* DeclarationBuilder::getFunctionData(char*& text, Declaration* declaration)
	{
		std::string name;
		readString(text, name, [](char symbol) -> bool {
			return isalpha(symbol) || isdigit(symbol) || symbol == '_';
			});

		Function* function = functionManager->get(name);
		if (Declaration* recursion = dynamic_cast<Declaration*>(function)) {
			SyntaxTree* tree = recursion->getTree();
			if (!tree)
			{
				function = declaration;
			}
		}
		else
		{
			function = function->getClone();
		}

		skipSpaces(text);

		if (*(text++) != '(')
		{
			text--;
			SyntaxNode* node = new SyntaxNode();
			node->data = new FunctionData(function);
			return node;
		}

		return getFunctionCall(text, declaration, function);
	}


	void DeclarationBuilder::declare(std::string const& line)
	{
		char* input = (char*)line.c_str();

		std::string name;
		readString(input, name, [](char symbol) -> bool {
			return isalpha(symbol) || isdigit(symbol) || symbol == '_';
		});

		skipSpaces(input);
		if (*input++ != '<' && *input++ != '-')
			throw SolverException("Function declaration must have arrow operator!!!");
		input++;
		skipSpaces(input);

		Declaration* declaration = new Declaration(nullptr, name);
		functionManager->add(name, declaration);
		
		#ifdef _DEBUG
		Debuger& debuger = Debuger::getInstance();
		debuger << std::endl;
		debuger << std::endl;
		debuger << "##########[Declaration Builder]##########" << std::endl;
		debuger << "Building: " << std::endl;
		debuger << line << std::endl;
		#endif

		SyntaxNode* node = getExpression(input, declaration);
		SyntaxTree* result = new SyntaxTree(node);
		declaration->setTree(result);

		#ifdef _DEBUG
		debuger << "Result:" << std::endl;
		debuger << declaration->getName() << " = ";
		debuger.increaseSpaces(8);
		debuger << *result << std::endl;
		debuger.decreaseSpaces(8);
		debuger << "#######################################" << std::endl;
		debuger << std::endl;
		debuger << "Declaration was sucessfull!!!" << std::endl;
		#endif
	}
}
