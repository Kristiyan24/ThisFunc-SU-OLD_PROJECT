#ifndef __EQ_FUNCTION_H_
#define __EQ_FUNCTION_H_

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

    class EqFunction : public Function
    {
    public:
        EqFunction() = default;
        EqFunction(EqFunction const& otherFunction) = default;
        EqFunction(EqFunction&& otherFunction) noexcept = default;
        ~EqFunction() noexcept = default;

        EqFunction& operator=(EqFunction const& otherFunction) = default;
        EqFunction& operator=(EqFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* EqFunction::getClone() const
    {
        return new EqFunction(*this);
    }

    std::string EqFunction::trigger() const
    {
        return "eq";
    }

    void EqFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("EqFunction must have 2 arguments!!!");
        }
    }

    
    std::string EqFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* EqFunction::getResult(std::vector<Data*> const& arguments) const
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

        bool eq = (double)(*argument1) == (double)(*argument2);

        delete argument1;
        delete argument2;

        Data* result = (eq) ? new Number(1) : new Number(0);

        return result;
    }

    void EqFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("EqFunction can only have 2 arguments!!!");
        }
        else if (!expression)
        {
            throw FunctionException("EqFunction can not have nullptr argument!!!");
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
            throw FunctionException("EqFunction accept only numbers as arguments");
        }
    }
}

#endif