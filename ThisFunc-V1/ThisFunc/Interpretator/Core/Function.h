#ifndef __FUNCTION_H_
#define __FUNCTION_H_

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <new>
#include <map>

#include "Expression.h"
#include "Variable.h"

namespace Core
{
    class Function : public Expression
    {
    public:
        Function();
        Function(Function const& otherFunction);
        Function(Function&& otherFunction) noexcept;
        virtual ~Function() noexcept;

        Function& operator=(Function const& otherFunction);
        Function& operator=(Function&& otherFunction) noexcept;
        virtual Expression* getClone() const = 0;

        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const = 0;
        
        virtual std::string trigger() const = 0;
        virtual std::string exprType() const override;
        
        virtual size_t maxVariableIndex() const;
        virtual size_t variablesCount() const;
        virtual bool setVariables(std::vector<Expression*> const& variables);
        virtual void setExpressions(std::vector<Expression*> const& expressions);

        Expression const* getExpression(size_t index) const;
        bool hasExpression(Expression* expression) const;
        void addExpression(Expression* expression);
        Expression* removeExpression(size_t index);
        size_t expressionCount() const;

    protected:
        void variablesRecursion(std::map<Function*, std::vector<size_t>>& variablesMap) const;
    
    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const = 0;

    protected:
        virtual void checkExpressionsCount(size_t count) const = 0;

    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(Function const& otherFunction);
        void Move(Function&& otherFunction) noexcept;
        void Free() noexcept;

    protected:
        std::vector<Expression*> expressions;
    };

    Function::Function()
    {

    }

    Function::Function(Function const& otherFunction) 
    {
        this->Copy(otherFunction);
    }

    Function::Function(Function&& otherFunction) noexcept
    {
        this->Move(std::move(otherFunction));
    }

    Function::~Function() noexcept
    {
        this->Free();
    }

    Function& Function::operator=(Function const& otherFunction)
    {
        if (this != &otherFunction)
        {
            this->Free();
            this->Copy(otherFunction);
        }
        return *this;
    }

    Function& Function::operator=(Function&& otherFunction) noexcept
    {
        if (this != &otherFunction)
        {
            this->Move(std::move(otherFunction));
        }
        return *this;
    }

    size_t Function::maxVariableIndex() const
    {
        std::map<Function*, std::vector<size_t>> variablesMap;
        variablesRecursion(variablesMap);

        if (variablesMap.size() == 0)
        {
            return false;
        }

        size_t maxIndex = 0;
        for (std::map<Function*, std::vector<size_t>>::iterator it = variablesMap.begin(); it != variablesMap.end(); it++)
        {
            Function* function = it->first;
            std::vector<size_t>& variablesIndexes = it->second;

            size_t variablesCount = variablesIndexes.size();
            for (size_t i = 0; i < variablesCount; i++)
            {
                Variable* variable = (Variable*)function->getExpression(variablesIndexes[i]);
                size_t variableIndex = variable->getIndex();

                if (variableIndex > maxIndex)
                {
                    maxIndex = variableIndex;
                }
            }
        }

        return maxIndex;
    }

    size_t Function::variablesCount() const
    {
        return maxVariableIndex() + 1;
    }

    bool Function::setVariables(std::vector<Expression*> const& variables)
    {
        std::map<Function*, std::vector<size_t>> variablesMap;
        variablesRecursion(variablesMap);

        if (variablesMap.size() == 0)
        {
            return false;
        }

        size_t maxIndex = 0;
        for (std::map<Function*, std::vector<size_t>>::iterator it = variablesMap.begin(); it != variablesMap.end(); it++)
        {
            Function* function = it->first;
            std::vector<size_t>& variablesIndexes = it->second;

            size_t variablesCount = variablesIndexes.size();
            for (size_t i = 0; i < variablesCount; i++)
            {
                Variable* variable = (Variable*)function->getExpression(variablesIndexes[i]);
                size_t variableIndex = variable->getIndex();

                if (variableIndex > maxIndex)
                {
                    maxIndex = variableIndex;
                }
            }
        }

        if (variables.size() != maxIndex + 1)
        {
            std::string message = this->trigger() + "Function must have " + std::to_string(maxIndex + 1) + ((maxIndex + 1 == 1) ? "argument" : " arguments") + "!!!";
            throw CoreException(message.c_str());
        }

        for (std::map<Function*, std::vector<size_t>>::iterator it = variablesMap.begin(); it != variablesMap.end(); it++)
        {
            Function* function = it->first;
            std::vector<size_t>& variablesIndexes = it->second;

            size_t variablesCount = variablesIndexes.size();
            for (size_t i = 0; i < variablesCount; i++)
            {
                Variable* variable = (Variable*)function->getExpression(variablesIndexes[i]);
                size_t variableIndex = variable->getIndex();

                function->checkExpression(variablesIndexes[i], variables[variableIndex]);
            }
        }

        for (std::map<Function*, std::vector<size_t>>::iterator it = variablesMap.begin(); it != variablesMap.end(); it++)
        {
            Function* function = it->first;
            std::vector<size_t>& variablesIndexes = it->second;

            size_t variablesCount = variablesIndexes.size();
            for (size_t i = 0; i < variablesCount; i++)
            {
                Variable* variable = (Variable*)function->getExpression(variablesIndexes[i]);
                size_t variableIndex = variable->getIndex();
                delete variable;

                function->expressions[variablesIndexes[i]] = variables[variableIndex]->getClone();
            }
        }

        return true;
    }

    void Function::setExpressions(std::vector<Expression*> const& expressions)
    {
        checkExpressionsCount(expressions.size());

        for (size_t i = 0; i < expressions.size(); i++)
        {
            checkExpression(i, expressions[i]);
        }

        for (size_t i = 0; i < expressions.size(); i++)
        {
            this->addExpression(expressions[i]);
        }
    }

    Expression const* Function::getExpression(size_t index) const
    {
        if (index >= expressionCount())
        {
            throw FunctionException("Function does not have that much expressions in it!!!");
        }

        return this->expressions[index];
    }

    bool Function::hasExpression(Expression* expression) const
    {
        if (!expression)
        {
            throw FunctionException("Function can not have nullptr expression in it");
        }

        size_t count = expressionCount();
        for (size_t i = 0; i < count; i++)
        {
            if (this->expressions[i] == expression)
            {
                return true;
            }
        }

        return false;
    }

    void Function::addExpression(Expression* expression)
    {
        if (hasExpression(expression))
        {
            throw FunctionException("Can not add expression that is already in the function!!!");
        }

        checkExpression(expressionCount(), expression);
        this->expressions.push_back(expression);
    }

    Expression* Function::removeExpression(size_t index)
    {
        Expression* removed = (Expression*)getExpression(index);
        this->expressions.erase(this->expressions.begin() + index);
        return removed;
    }

    size_t Function::expressionCount() const
    {
        return this->expressions.size();
    }

    void Function::variablesRecursion(std::map<Function*, std::vector<size_t>>& variablesMap) const
    {
        std::queue<Function*> queue;
        queue.push((Function*)this);

        while(!queue.empty())
        {
            Function* function = queue.front();
            queue.pop();

            size_t count = function->expressionCount();
            for (size_t i = 0; i < count; i++)
            {
                Expression const* expression = function->expressions[i];
                if (expression->exprType().find("Variable") != std::string::npos)
                {
                    variablesMap[function].push_back(i);
                    
                }
                else if (expression->exprType().find("Function") != std::string::npos)
                {
                    queue.push(((Function*)expression));
                }
                else
                {
                    continue;
                }
            }
        }
    }

    void Function::Copy(Function const& otherFunction)
    {
        size_t size = otherFunction.expressions.size();
        for (size_t i = 0; i < size; i++)
        {
            Expression* expression = otherFunction.expressions[i]->getClone();
            expressions.push_back(expression);
        }
    }

    void Function::Move(Function&& otherFunction) noexcept
    {
        this->expressions = std::move(otherFunction.expressions);
    }

    void Function::Free() noexcept
    {
        size_t size = this->expressions.size();
        for (size_t i = 0; i < size; i++)
        {
            delete this->expressions[i];
            this->expressions[i] = nullptr;
        }
        this->expressions.clear();
    }

    std::string Function::exprType() const
    {
        return std::string("Function") + std::string(" - ") + trigger();
    }

    void Function::output(std::ostream& out) const
    {
        out << trigger();
        out << "(";
        size_t size = expressions.size();
        if (size != 0)
        {
            for (size_t i = 0; i < size - 1; i++)
            {
                out << *expressions[i];
                out << ", ";
            }
            out << *expressions[size - 1];
        }
        out << ")";
    }
}

#endif