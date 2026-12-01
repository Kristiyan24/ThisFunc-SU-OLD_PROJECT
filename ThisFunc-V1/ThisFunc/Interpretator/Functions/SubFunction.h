#ifndef __SUB_FUNCTION_H_
#define __SUB_FUNCTION_H_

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

    class SubFunction : public Function
    {
    public:
        SubFunction() = default;
        SubFunction(SubFunction const& otherFunction) = default;
        SubFunction(SubFunction&& otherFunction) noexcept = default;
        ~SubFunction() noexcept = default;

        SubFunction& operator=(SubFunction const& otherFunction) = default;
        SubFunction& operator=(SubFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* SubFunction::getClone() const
    {
        return new SubFunction(*this);
    }

    std::string SubFunction::trigger() const
    {
        return "sub";
    }

    void SubFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("SubFunction must have 2 arguments!!!");
        }
    }
    
    std::string SubFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* SubFunction::getResult(std::vector<Data*> const& arguments) const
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

        double sub = (double)(*argument1) - (double)(*argument2);

        delete argument1;
        delete argument2;

        Data* result = new Number(sub);

        return result;
    }

    void SubFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("SubFunction can only have 2 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("SubFunction can not have nullptr argument!!!");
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
            throw FunctionException("SubFunction accept only numbers as arguments");
        }
    }
}

#endif