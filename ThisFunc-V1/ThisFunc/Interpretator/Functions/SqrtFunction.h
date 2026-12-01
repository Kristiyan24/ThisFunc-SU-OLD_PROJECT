#ifndef __SQRT_FUNCTION_H_
#define __SQRT_FUNCTION_H_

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

    class SqrtFunction : public Function
    {
    public:
        SqrtFunction() = default;
        SqrtFunction(SqrtFunction const& otherFunction) = default;
        SqrtFunction(SqrtFunction&& otherFunction) noexcept = default;
        ~SqrtFunction() noexcept = default;

        SqrtFunction& operator=(SqrtFunction const& otherFunction) = default;
        SqrtFunction& operator=(SqrtFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* SqrtFunction::getClone() const
    {
        return new SqrtFunction(*this);
    }

    std::string SqrtFunction::trigger() const
    {
        return "sqrt";
    }

    void SqrtFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("SqrtFunction must have only 1 arguments!!!");
        }
    }
    
    std::string SqrtFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* SqrtFunction::getResult(std::vector<Data*> const& arguments) const
    {
        Number* argument = nullptr;
        try
        {
            argument = (Number*)expressions[0]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument;
            throw exception;
        }

        double sqrt = std::sqrt((double)(*argument));

        delete argument;

        Data* result = new Number(sqrt);

        return result;
    }

    void SqrtFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw FunctionException("SqrtFunction can only have 1 argument!!!");
        }

        if (!expression)
        {
            throw FunctionException("SqrtFunction can not have nullptr argument!!!");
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
            throw FunctionException("SqrtFunction accept only number as argument");
        }
    }
}

#endif