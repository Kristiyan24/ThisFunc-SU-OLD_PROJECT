#ifndef __HEAD_FUNCTION_H_
#define __HEAD_FUNCTION_H_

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

    class HeadFunction : public Function
    {
    public:
        HeadFunction() = default;
        HeadFunction(HeadFunction const& otherFunction) = default;
        HeadFunction(HeadFunction&& otherFunction) noexcept = default;
        ~HeadFunction() noexcept = default;

        HeadFunction& operator=(HeadFunction const& otherFunction) = default;
        HeadFunction& operator=(HeadFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* HeadFunction::getClone() const
    {
        return new HeadFunction(*this);
    }

    std::string HeadFunction::trigger() const
    {
        return "head";
    }
    
    std::string HeadFunction::getResultType() const
    {
        return "Data - Number";
    }

    void HeadFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("HeadFunction must have only 1 argument!!!");
        }
    }
    
    Data* HeadFunction::getResult(std::vector<Data*> const& arguments) const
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
            throw FunctionException("Can not get head of empty list of numbers!!!");
        }

        Number* head = (Number*)argument->getAt(0)->getClone();

        delete argument;

        return head;
    }

    void HeadFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw FunctionException("HeadFunction can only have 1 argument!!!");
        }
        else if (!expression)
        {
            throw FunctionException("HeadFunction can not have nullptr argument!!!");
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
            throw FunctionException("HeadFunction accept only list of numbers as argument");
        }
    }
}

#endif