#ifndef __EXPRESSION_BUILDER_H_
#define __EXPRESSION_BUILDER_H_

#include <iostream>
#include <stack>
#include <queue>
#include <new>

#include "FunctionManager.h"

#include "../Core/Core.h"
#include "../DataTypes/DataTypes.h"
#include "../Functions/Functions.h"

namespace Solvers
{
	using namespace Core;
	using namespace DataTypes;
	using namespace Functions;
	using namespace Exceptions;

	class ExpressionBuilder
	{
	public:
		ExpressionBuilder() = default;
		ExpressionBuilder(ExpressionBuilder const& otherBuilder) = default;
		ExpressionBuilder(ExpressionBuilder&& otherBuilder) noexcept = default;
		~ExpressionBuilder() noexcept = default;

		ExpressionBuilder& operator=(ExpressionBuilder const& otherExpressionBuilder) = default;
		ExpressionBuilder& operator=(ExpressionBuilder&& otherExpressionBuilder) noexcept = default;

		Expression* getExpression(std::string const& input) const;

		std::string getPostfix(std::string const& input) const;
		Expression* processPostfix(std::string const& postfix) const;
		void processPostfixRecursion(std::string const& postfix, std::stack<Expression*>& expressions, size_t& index) const;
	};

	Expression* ExpressionBuilder::getExpression(std::string const& input) const
	{
		std::string postfix = getPostfix(input);
		Expression* expression = processPostfix(postfix);
		return expression;
	}

	std::string ExpressionBuilder::getPostfix(std::string const& input) const
	{
		std::stack<std::string> data;
		std::stack<std::string> functions;
		std::stack<bool> brackets;
		bool finish = false;

		try
		{
			size_t inputSize = input.size();
			for (size_t i = 0; i < inputSize; i++)
			{
				char symbol = input[i];

				if (symbol == ' ')
				{
					continue;
				}
				else if (symbol == ',')
				{
					data.push(",");
					continue;
				}
				else if (finish && i != inputSize - 1)
				{
					throw InterpretatorException("There is a text after the function that blocks the execution!!!");
				}
				else if (symbol == ')')
				{
					if (brackets.empty())
					{
						throw InterpretatorException("There are more closing brackets than openning brackets!!!");
					}
					brackets.pop();

					size_t argumentRepeater = 0;
					std::stack<bool> commaChecker;
					size_t dataSize = data.size();

					std::string function;
					function += "(";

					while (!data.empty())
					{
						if (data.top() == " ")
						{
							if (function.back() == ',')
							{
								throw InterpretatorException("Function has missing argument!!!");
							}

							data.pop();
							break;
						}
						if (data.top() != ",")
						{
							commaChecker.push(true);
							argumentRepeater++;
						}
						else
						{
							if (commaChecker.empty())
							{
								throw InterpretatorException("Function has missing argument!!!");
							}
							commaChecker.pop();
							argumentRepeater--;
						}

						if (argumentRepeater >= 2)
						{
							throw InterpretatorException("Function has missing comma!!!");
						}

						function += data.top();
						data.pop();
					}
					function += ")";

					std::string functionName = functions.top();
					functions.pop();

					if (!FunctionManager::getInstance().hasFunction(functionName))
					{
						throw InterpretatorException("Unregistered function is called for execution!!!");
					}

					function += functionName;

					data.push(function);

					if (brackets.empty())
					{
						finish = true;
					}
				}
				else if (symbol == '(')
				{
					if (data.empty())
					{
						throw InterpretatorException("Can not run function without name!!!");
					}

					brackets.push(true);
					std::string functionName = data.top();

					if (data.top().find("#") != std::string::npos)
					{
						throw InterpretatorException("Function name can have hashtag symbol!!!");
					}
					if (data.top().find("-") != std::string::npos)
					{
						throw InterpretatorException("Function name can have minus symbol!!!");
					}
					if (data.top().find(".") != std::string::npos)
					{
						throw InterpretatorException("Function name can have dot symbol!!!");
					}

					functions.push(functionName);
					data.pop();
					data.push(" ");
				}
				else if (std::isalpha(symbol) || std::isdigit(symbol) || symbol == '.' || symbol == '#' || symbol == '-')
				{
					i++;
					char before = symbol;
					size_t digits = 0;
					size_t letters = 0;
					size_t dots = 0;
					size_t hashtags = 0;
					size_t minuses = 0;

					if (std::isdigit(symbol))
					{
						digits++;
					}
					else if (std::isalpha(symbol))
					{
						letters++;
					}
					else if (symbol == '.')
					{
						dots++;
					}
					else if (symbol == '#')
					{
						hashtags++;
					}
					else
					{
						minuses++;
					}

					std::string text = std::string(1, before);
					while (true)
					{
						char next = input[i];
						if (std::isalpha(next))
						{
							if (std::isdigit(before))
							{
								throw InterpretatorException("Number can not have letter between digits or can not have letter next to his digit or there is a missing comma!!!");
							}
							if (before == '-')
							{
								throw InterpretatorException("There is minus symbol before letter!!!");
							}
							if (before == '#')
							{
								throw InterpretatorException("There is hashtag symbol before letter!!!");
							}
							if (before == '.')
							{
								throw InterpretatorException("There is dot symbol before letter!!!");
							}
							letters++;
						}
						else if (next == '.')
						{
							if (std::isalpha(before))
							{
								throw InterpretatorException("There is dot symbol after letter!!!");
							}
							if (before == '-')
							{
								throw InterpretatorException("There is dot symbol after minus symbol!!!");
							}
							if (before == '#')
							{
								throw InterpretatorException("There is dot symbol after minus symbol!!!");
							}

							if (before == '.')
							{
								throw InterpretatorException("There are multiple dots next to each other!!!");
							}
							dots++;
						}
						else if (next == '#')
						{
							if (std::isalpha(before))
							{
								throw InterpretatorException("There is hashtag after letter!!!");
							}
							if (std::isdigit(before))
							{
								throw InterpretatorException("There is hashtag after number!!!");
							}
							if (before == '-')
							{
								throw InterpretatorException("There is hashtag after misnus symbol!!!");
							}
							if (before == '#')
							{
								throw InterpretatorException("There is hashtag symbol after hashtag symbol!!!");
							}
							if (before == '.')
							{
								throw InterpretatorException("There is hashtag symbol after dot symbol!!!");
							}
							hashtags++;
						}
						else if (next == '-')
						{
							if (std::isalpha(before))
							{
								throw InterpretatorException("There is minus symbol after letter!!!");
							}
							if (std::isdigit(before))
							{
								throw InterpretatorException("There is minus symbol after digit!!!");
							}
							if (before == '-')
							{
								throw InterpretatorException("There is minus symbol after misnus symbol symbol!!!");
							}
							if (before == '#')
							{
								throw InterpretatorException("There is minus symbol after hashtag symbol!!!");
							}
							if (before == '.')
							{
								throw InterpretatorException("There is minus symbol after dot symbol!!!");
							}
							minuses++;
						}
						else if (std::isdigit(next))
						{
							digits++;
						}
						else
						{
							break;
						}

						before = input[i];
						text += before;
						i++;
					}
					i--;

						
					if (std::isalpha(symbol) && letters >= 1 && !(hashtags == 0 && minuses == 0 && dots == 0))
					{
						throw InterpretatorException("There is function name that is not valid!!!");
					}
					else if (std::isdigit(symbol) && digits >= 1 && !((dots == 0 || dots == 1) && letters == 0 && hashtags == 0 && minuses == 0))
					{
						throw InterpretatorException("There is a positive number that is not valid!!!");
					}
					else if(symbol == '-' && minuses == 1 && digits >= 1 && !((dots == 0 || dots == 1) && letters == 0 && hashtags == 0))
					{
						throw InterpretatorException("There is a negative number that is not valid!!!");
					}
					else if (symbol == '#' && hashtags == 1 && digits >= 1 && !(dots == 0 && minuses == 0))
					{
						throw InterpretatorException("There is an argument that is not valid!!!");
					}


					data.push(text);
				}
				else
				{
					throw InterpretatorException("There is a symbol that is not recognized by this program!!!");
				}
			}

			if (!brackets.empty())
			{
				throw InterpretatorException("There are more opennig brackets than closing brackets!!!");
			}

			std::string result;
			while (!data.empty())
			{
				result += data.top();
				data.pop();
			}

			return result;
		}
		catch (InterpretatorException const& exception)
		{
			while (!data.empty()) { data.top().clear(); data.pop(); }
			while (!functions.empty()) { functions.top().clear(); functions.pop(); }
			while (!brackets.empty()) { brackets.pop(); }
			throw exception;
		}
		catch (...)
		{
			while (!data.empty()) { data.top().clear(); data.pop(); }
			while (!functions.empty()) { functions.top().clear(); functions.pop(); }
			while (!brackets.empty()) { brackets.pop(); }
			throw InterpretatorException("Unknown error while processing the equation!!!");
		}
	}

	Expression* ExpressionBuilder::processPostfix(std::string const& postfix) const
	{
		std::stack<Expression*> expressions;
		try
		{
			size_t index = 0;
			processPostfixRecursion(postfix, expressions, index);
			if (expressions.size() > 1)
			{
				throw InterpretatorException("There are unbuilded expressions!!!");
			}
			return expressions.top();
		}
		catch (InterpretatorException const& exception)
		{
			while (!expressions.empty())
			{
				delete expressions.top();
				expressions.pop();
			}
			throw exception;
		}
		catch (const std::exception&)
		{
			while (!expressions.empty())
			{
				delete expressions.top();
				expressions.pop();
			}

			throw InterpretatorException("There is unknown exception!!!");
		}
	}

	void ExpressionBuilder::processPostfixRecursion(std::string const& postfix, std::stack<Expression*>& expressions, size_t& index) const
	{
		size_t argumentsCount = 0;
		for (size_t& i = index; i < postfix.size(); i++)
		{
			char symbol = postfix[i];
			if (symbol == ',')
			{
				continue;
			}
			if (isdigit(symbol) || symbol == '-')
			{
				if (symbol == '-')
				{
					i++;
				}

				double number = 0;
				while (std::isdigit(postfix[i]) || postfix[i] == '.' || postfix[i] == '-')
				{
					number *= 10;
					number += postfix[i] - '0';
					i++;
				}
				i--;

				if (symbol == '-')
				{
					number *= -1;
				}

				expressions.push(new Number(number));
				argumentsCount++;
			}
			else if (isalpha(symbol))
			{
				std::string text;
				while (std::isalpha(postfix[i]) || std::isdigit(postfix[i]) || postfix[i] == '.' || postfix[i] == '#')
				{
					text += postfix[i];
					i++;
				}
				i--;

				FunctionManager& functionManager = FunctionManager::getInstance();
				Function const* function = functionManager.getFunction(text);

				if (!function)
				{
					throw InterpretatorException("Unregistered function is called for execution!!!");
				}

				Function* result = (Function*)function->getClone();
				Identification* identification = new Identification(result);

				expressions.push(identification);
				argumentsCount++;
			}
			else if (symbol == '#')
			{
				std::string text;
				while (std::isalpha(postfix[i]) || std::isdigit(postfix[i]) || postfix[i] == '.' || postfix[i] == '#')
				{
					text += postfix[i];
					i++;
				}
				i--;

				Variable* result = new Variable(text);
				expressions.push(result);
				argumentsCount++;
			}
			else if (symbol == '(')
			{
				i++;
				processPostfixRecursion(postfix, expressions, i);
				argumentsCount++;
			}
			else if (symbol == ')')
			{
				i++;
				std::string functionName;
				while (std::isalpha(postfix[i]) || std::isdigit(postfix[i]) || postfix[i] == '.' || postfix[i] == '#')
				{
					functionName += postfix[i];
					i++;
				}
				i--;
				
				FunctionManager& functionManager = FunctionManager::getInstance();
				Function const* function = functionManager.getFunction(functionName);
				
				if (!function)
				{
					throw InterpretatorException("Unregistered function is called for execution!!!");
				}

				std::vector<Expression*> arguments;
				for (size_t i = 0; i < argumentsCount; i++)
				{
					Expression* expression = expressions.top();
					expressions.pop();
					arguments.push_back(expression);
				}

				bool declaration = false;
				if (function->exprType().find("Declaration") != std::string::npos)
				{
					declaration = true;
				}

				Function* result = nullptr;
				try
				{
					result = (Function*)function->getClone();
					bool haveVariables = result->setVariables(arguments);

					if (!declaration && !haveVariables)
					{
						if (result->expressionCount() > 0)
						{
							throw InterpretatorException("There is a function that does not need arguments!!!");
						}

						result->setExpressions(arguments);
					}
					
					if (haveVariables)
					{
						for (size_t i = 0; i < arguments.size(); i++)
						{
							delete arguments[i];
						}
					}

					expressions.push(result);
					return;
				}
				catch (InterpretatorException const& exception)
				{
					delete result;
					throw exception;
				}
			}
			else
			{
				throw InterpretatorException("Unknown exception!!!");
			}
		}
	}

}

#endif