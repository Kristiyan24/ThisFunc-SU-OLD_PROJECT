#ifndef __DIV_FUNCTION_H_
#define __DIV_FUNCTION_H_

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

    class DivFunction : public Function
    {
    public:
        DivFunction() = default;
        DivFunction(DivFunction const& otherFunction) = default;
        DivFunction(DivFunction&& otherFunction) noexcept = default;
        ~DivFunction() noexcept = default;

        DivFunction& operator=(DivFunction const& otherFunction) = default;
        DivFunction& operator=(DivFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* DivFunction::getClone() const
    {
        return new DivFunction(*this);
    }

    std::string DivFunction::trigger() const
    {
        return "div";
    }
    
    void DivFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("DivFunction must have 2 arguments!!!");
        }
    }

    std::string DivFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* DivFunction::getResult(std::vector<Data*> const& arguments) const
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

        if ((double)(*argument2) == 0)
        {
            delete argument1;
            delete argument2;
            throw FunctionException("DivFunction can not divide on zero!!!");
        }

        double sub = (double)(*argument1) / (double)(*argument2);

        delete argument1;
        delete argument2;

        Data* result = new Number(sub);

        return result;
    }

    void DivFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("DivFunction can only have 2 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("DivFunction can not have nullptr argument!!!");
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
            throw FunctionException("DivFunction accept only numbers as arguments");
        }
    }
}

#endif