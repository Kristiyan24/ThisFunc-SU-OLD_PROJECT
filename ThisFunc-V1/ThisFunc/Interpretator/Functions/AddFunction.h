#ifndef __SUM_FUNCTION_H_
#define __SUM_FUNCTION_H_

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

    class AddFunction : public Function
    {
    public:
        AddFunction() = default;
        AddFunction(AddFunction const& otherFunction) = default;
        AddFunction(AddFunction&& otherFunction) noexcept = default;
        ~AddFunction() noexcept = default;

        AddFunction& operator=(AddFunction const& otherFunction) = default;
        AddFunction& operator=(AddFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* AddFunction::getClone() const
    {
        return new AddFunction(*this);
    }

    std::string AddFunction::trigger() const
    {
        return "add";
    }
    
    void AddFunction::checkExpressionsCount(size_t count) const
    {
        if (count < 2)
        {
            throw FunctionException("AddFunction must have minimum 2 arguments");
        }
    }

    std::string AddFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* AddFunction::getResult(std::vector<Data*> const& arguments) const
    {
        double sum = 0;
        Number* argument = nullptr;
        try
        {
            size_t count = expressionCount();
            for (size_t i = 0; i < count; i++)
            {
                argument = (Number*)expressions[i]->getResult(arguments);
                sum += (double)(*argument);
                delete argument;
                argument = nullptr;
            }
        }
        catch (InterpretatorException const& exception)
        {
            delete argument;
            throw exception;
        }

        Data* result = new Number(sum);

        return result;
    }

    void AddFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (!expression)
        {
            throw FunctionException("AddFunction can not have nullptr argument!!!");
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
            throw FunctionException("AddFunction accept only numbers as arguments");
        }
    }
}

#endif