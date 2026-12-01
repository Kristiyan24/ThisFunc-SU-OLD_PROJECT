#ifndef __COS_FUNCTION_H_
#define __COS_FUNCTION_H_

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

    class CosFunction : public Function
    {
    public:
        CosFunction() = default;
        CosFunction(CosFunction const& otherFunction) = default;
        CosFunction(CosFunction&& otherFunction) noexcept = default;
        ~CosFunction() noexcept = default;

        CosFunction& operator=(CosFunction const& otherFunction) = default;
        CosFunction& operator=(CosFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* CosFunction::getClone() const
    {
        return new CosFunction(*this);
    }

    std::string CosFunction::trigger() const
    {
        return "cos";
    }

    void CosFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("CosFunction must have only 1 argument!!!");
        }
    }
    
    std::string CosFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* CosFunction::getResult(std::vector<Data*> const& arguments) const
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
        double cos = std::cos((double)(*argument) * (PI / 180.0));
        cos = std::round(cos * 10000.0) / 10000.0;

        delete argument;

        Data* result = new Number(cos);

        return result;
    }

    void CosFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw FunctionException("CosFunction can only have 1 argument!!!");
        }

        if (!expression)
        {
            throw FunctionException("CosFunction can not have nullptr argument!!!");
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
            throw FunctionException("CosFunction accept only number as argument");
        }
    }
}

#endif