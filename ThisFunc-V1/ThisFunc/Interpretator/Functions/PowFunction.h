#ifndef __POW_FUNCTION_H_
#define __POW_FUNCTION_H_

#include <iostream>
#include <cmath>
#include <new>

#include "../Core/Core.h"
#include "../DataTypes/DataTypes.h"
#include "../Exceptions/Exceptions.h"

namespace Functions
{
    using namespace Core;
    using namespace DataTypes;
    using namespace Exceptions;

    class PowFunction : public Function
    {
    public:
        PowFunction() = default;
        PowFunction(PowFunction const& otherFunction) = default;
        PowFunction(PowFunction&& otherFunction) noexcept = default;
        ~PowFunction() noexcept = default;

        PowFunction& operator=(PowFunction const& otherFunction) = default;
        PowFunction& operator=(PowFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* PowFunction::getClone() const
    {
        return new PowFunction(*this);
    }

    std::string PowFunction::trigger() const
    {
        return "pow";
    }

    void PowFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("PowFunction must have 2 arguments!!!");
        }
    }
    
    std::string PowFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* PowFunction::getResult(std::vector<Data*> const& arguments) const
    {
        Number* argument1 = nullptr;
        Number* argument2 = nullptr;
        try
        {
            argument1 = (Number*)expressions[0]->getResult(arguments);
            argument2 = (Number*)expressions[1]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument1;
            delete argument2;
            throw exception;
        }

        double pow = std::pow((double)(*argument1), (double)(*argument2));

        delete argument1;
        delete argument2;

        Data* result = new Number(pow);

        return result;
    }

    void PowFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("PowFunction can only have 2 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("PowFunction can not have nullptr argument!!!");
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
            throw FunctionException("PowFunction accept only numbers as arguments");
        }
    }
}

#endif