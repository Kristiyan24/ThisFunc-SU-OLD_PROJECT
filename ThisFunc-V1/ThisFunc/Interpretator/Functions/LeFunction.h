#ifndef __LE_FUNCTION_H_
#define __LE_FUNCTION_H_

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

    class LeFunction : public Function
    {
    public:
        LeFunction() = default;
        LeFunction(LeFunction const& otherFunction) = default;
        LeFunction(LeFunction&& otherFunction) noexcept = default;
        ~LeFunction() noexcept = default;

        LeFunction& operator=(LeFunction const& otherFunction) = default;
        LeFunction& operator=(LeFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* LeFunction::getClone() const
    {
        return new LeFunction(*this);
    }

    std::string LeFunction::trigger() const
    {
        return "le";
    }
    
    void LeFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("LeFunction must have two 2 arguments!!!");
        }
    }

    std::string LeFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* LeFunction::getResult(std::vector<Data*> const& arguments) const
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

        bool le = ((double)(*argument1) <= (double)(*argument2)) ? true : false;

        delete argument1;
        delete argument2;

        Data* result = new Number(((double)le));

        return result;
    }

    void LeFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("LeFunction must have two 2 arguments!!!");
        }
        else if (!expression)
        {
            throw FunctionException("LeFunction can not have nullptr argument!!!");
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
            throw FunctionException("LeFunction accept only numbers as arguments");
        }
    }
}

#endif