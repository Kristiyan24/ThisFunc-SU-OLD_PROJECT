#ifndef __SIN_FUNCTION_H_
#define __SIN_FUNCTION_H_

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

    class SinFunction : public Function
    {
    public:
        SinFunction() = default;
        SinFunction(SinFunction const& otherFunction) = default;
        SinFunction(SinFunction&& otherFunction) noexcept = default;
        ~SinFunction() noexcept = default;

        SinFunction& operator=(SinFunction const& otherFunction) = default;
        SinFunction& operator=(SinFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* SinFunction::getClone() const
    {
        return new SinFunction(*this);
    }

    std::string SinFunction::trigger() const
    {
        return "sin";
    }

    void SinFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("SinFunction must have only 1 argument!!!");
        }
    }
    
    std::string SinFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* SinFunction::getResult(std::vector<Data*> const& arguments) const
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

        double const PI = 3.14159265358979323846;
        double sin = std::sin((double)(*argument) * (PI / 180.0));

        delete argument;

        Data* result = new Number(sin);

        return result;
    }

    void SinFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw FunctionException("SinFunction can only have 1 argument!!!");
        }

        if (!expression)
        {
            throw FunctionException("SinFunction can not have nullptr argument!!!");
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
            throw FunctionException("SinFunction accept only number as argument");
        }
    }
}

#endif