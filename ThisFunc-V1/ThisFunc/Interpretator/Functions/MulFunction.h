#ifndef __MUL_FUNCTION_H_
#define __MUL_FUNCTION_H_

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

    class MulFunction : public Function
    {
    public:
        MulFunction() = default;
        MulFunction(MulFunction const& otherFunction) = default;
        MulFunction(MulFunction&& otherFunction) noexcept = default;
        ~MulFunction() noexcept = default;

        MulFunction& operator=(MulFunction const& otherFunction) = default;
        MulFunction& operator=(MulFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* MulFunction::getClone() const
    {
        return new MulFunction(*this);
    }

    std::string MulFunction::trigger() const
    {
        return "mul";
    }

    void MulFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("MulFunction must have 2 arguments!!!");
        }
    }
    
    std::string MulFunction::getResultType() const
    {
        return "Data - Number";
    }
    
    Data* MulFunction::getResult(std::vector<Data*> const& arguments) const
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

        double mul = (double)(*argument1) * (double)(*argument2);

        delete argument1;
        delete argument2;

        Data* result = new Number(mul);

        return result;
    }

    void MulFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("MulFunction must have 2 arguments!!!");

        }
        else if (!expression)
        {
            throw FunctionException("MulFunction can not have nullptr argument!!!");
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
            throw FunctionException("MulFunction accept only numbers as arguments");
        }
    }
}

#endif