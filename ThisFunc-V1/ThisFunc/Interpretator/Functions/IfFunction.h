#ifndef __IF_FUNCTION_H_
#define __IF_FUNCTION_H_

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

    class IfFunction : public Function
    {
    public:
        IfFunction() = default;
        IfFunction(IfFunction const& otherFunction) = default;
        IfFunction(IfFunction&& otherFunction) noexcept = default;
        ~IfFunction() noexcept = default;

        IfFunction& operator=(IfFunction const& otherFunction) = default;
        IfFunction& operator=(IfFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* IfFunction::getClone() const
    {
        return new IfFunction(*this);
    }

    std::string IfFunction::trigger() const
    {
        return "if";
    }
    
    void IfFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 3)
        {
            throw FunctionException("IfFunction must have 3 arguments!!!");
        }
    }
    
    std::string IfFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* IfFunction::getResult(std::vector<Data*> const& arguments) const
    {
        Number* argument1 = nullptr;
        Number* argument2 = nullptr;
        try
        {
            argument1 = (Number*)expressions[0]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument1;
            throw exception;
        }

        try
        {
            if ((double)(*argument1) != 0)
            {
                argument2 = (Number*)expressions[1]->getResult(arguments);
            }
            else
            {
                argument2 = (Number*)expressions[2]->getResult(arguments);
            }
            
        }
        catch (InterpretatorException const& exception)
        {
            delete argument1;
            delete argument2;
            throw exception;
        }

        double data = (double)(*argument2);

        delete argument1;
        delete argument2;

        Data* result = new Number(data);

        return result;
    }

    void IfFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 2)
        {
            throw FunctionException("IfFunction can only have 3 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("IfFunction can not have nullptr argument!!!");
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
            throw FunctionException("IfFunction accept only numbers as arguments");
        }
    }
}

#endif