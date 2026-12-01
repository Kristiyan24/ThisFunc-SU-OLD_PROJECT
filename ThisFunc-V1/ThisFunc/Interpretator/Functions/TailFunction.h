#ifndef __TAIL_FUNCTION_H_
#define __TAIL_FUNCTION_H_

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

    class TailFunction : public Function
    {
    public:
        TailFunction() = default;
        TailFunction(TailFunction const& otherFunction) = default;
        TailFunction(TailFunction&& otherFunction) noexcept = default;
        ~TailFunction() noexcept = default;

        TailFunction& operator=(TailFunction const& otherFunction) = default;
        TailFunction& operator=(TailFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* TailFunction::getClone() const
    {
        return new TailFunction(*this);
    }

    std::string TailFunction::trigger() const
    {
        return "tail";
    }

    void TailFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("TailFunction must have only 1 argument!!!");
        }
    }
    
    std::string TailFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* TailFunction::getResult(std::vector<Data*> const& arguments) const
    {
        List* argument = nullptr;
        try
        {
            argument = (List*)expressions[0]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument;
            throw exception;
        }

        if (argument->getSize() == 0)
        {
            delete argument;
            throw FunctionException("Can not get tail of empty list of numbers!!!");
        }

        Number* tail = (Number*)argument->getAt(argument->getSize() - 1)->getClone();

        delete argument;

        return tail;
    }

    void TailFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw FunctionException("TailFunction can only have 1 argument!!!");
        }

        if (!expression)
        {
            throw FunctionException("TailFunction can not have nullptr argument!!!");
        }
        else if (expression->getResultType().find("Variable") != std::string::npos)
        {
            return;
        }
        else if (expression->getResultType().find("List") != std::string::npos)
        {
            return;
        }
        else
        {
            throw FunctionException("TailFunction accept only list of numbers as argument");
        }
    }
}

#endif