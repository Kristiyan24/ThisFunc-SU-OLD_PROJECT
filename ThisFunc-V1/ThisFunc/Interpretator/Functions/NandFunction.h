#ifndef __NAND_FUNCTION_H_
#define __NAND_FUNCTION_H_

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

    class NandFunction : public Function
    {
    public:
        NandFunction() = default;
        NandFunction(NandFunction const& otherFunction) = default;
        NandFunction(NandFunction&& otherFunction) noexcept = default;
        ~NandFunction() noexcept = default;

        NandFunction& operator=(NandFunction const& otherFunction) = default;
        NandFunction& operator=(NandFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* NandFunction::getClone() const
    {
        return new NandFunction(*this);
    }

    std::string NandFunction::trigger() const
    {
        return "nand";
    }

    void NandFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("NandFunction must have 2 arguments!!!");
        }
    }
    
    std::string NandFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* NandFunction::getResult(std::vector<Data*> const& arguments) const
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

        bool result1 = (((bool)((double)*argument1)));
        if (!result1)
        {
            delete argument1;
            delete argument2;
            return new Number(1);
        }

        try
        {
            argument2 = (Number*)expressions[1]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument1;
            delete argument2;
            throw exception;
        }
        
        bool result2 = (((bool)((double)*argument2)));
        if (!result2)
        {
            delete argument1;
            delete argument2;
            return new Number(1);
        }

        return new Number(((double)(!result1 || !result2)));
    }

    void NandFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("NandFunction can only have 2 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("NandFunction can not have nullptr argument!!!");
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
            throw FunctionException("NandFunction accept only numbers as arguments");
        }
    }
}

#endif