#ifndef __LIST_FUNCTION_H_
#define __LIST_FUNCTION_H_

#include <iostream>
#include <new>

#include "../Core/Core.h"
#include "../DataTypes/DataTypes.h"
#include "../Exceptions/Exceptions.h"

namespace Functions
{
    using namespace Core;
    using namespace DataTypes;
    using namespace Exceptions;

    class ListFunction : public Function
    {
    public:
        ListFunction() = default;
        ListFunction(ListFunction const& otherFunction) = default;
        ListFunction(ListFunction&& otherFunction) noexcept = default;
        ~ListFunction() noexcept = default;

        ListFunction& operator=(ListFunction const& otherFunction) = default;
        ListFunction& operator=(ListFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* ListFunction::getClone() const
    {
        return new ListFunction(*this);
    }

    void ListFunction::checkExpressionsCount(size_t count) const
    {
        if (count == 0)
        {
            throw FunctionException("ListFunction must have minimum 1 argument");
        }
    }

    std::string ListFunction::trigger() const
    {
        return "list";
    }

    std::string ListFunction::getResultType() const
    {
        return "Data - List";
    }
    
    Data* ListFunction::getResult(std::vector<Data*> const& arguments) const
    {
        std::vector<Data*> numbers;
        
        try
        {
            size_t count = expressionCount();
            for (size_t i = 0; i < count; i++)
            {
                Number* argument = (Number*)expressions[i]->getResult(arguments);
                numbers.push_back(argument);
            }
        }
        catch (InterpretatorException const& exception)
        {
            size_t count = numbers.size();
            for (size_t i = 0; i < count; i++)
            {
                delete numbers[i];
            }

            throw exception;
        }

        Data* result = new List(numbers);

        return result;
    }

    void ListFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (!expression)
        {
            throw FunctionException("ListFunction can not have nullptr argument!!!");
        }
        else if (expression->getResultType().find("Variable") != std::string::npos)
        {
            return;
        }
        else if (expression->getResultType().find("Number") != std::string::npos)
        {
            return;
        }
        else
        {
            throw FunctionException("ListFunction accept only numbers as arguments");
        }
    }
}

#endif