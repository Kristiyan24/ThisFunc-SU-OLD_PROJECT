#ifndef __FILTER_FUNCTION_H_
#define __FILTER_FUNCTION_H_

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

    class FilterFunction : public Function
    {
    public:
        FilterFunction() = default;
        FilterFunction(FilterFunction const& otherFunction) = default;
        FilterFunction(FilterFunction&& otherFunction) noexcept = default;
        ~FilterFunction() noexcept = default;

        FilterFunction& operator=(FilterFunction const& otherFunction) = default;
        FilterFunction& operator=(FilterFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* FilterFunction::getClone() const
    {
        return new FilterFunction(*this);
    }

    std::string FilterFunction::trigger() const
    {
        return "filter";
    }

    void FilterFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("FilterFunction must have 2 arguments!!!");
        }
    }
    
    std::string FilterFunction::getResultType() const
    {
        return "Data - List";
    }
    
    Data* FilterFunction::getResult(std::vector<Data*> const& arguments) const
    {
        Identification* argument1 = nullptr;
        List* argument2 = nullptr;
        try
        {
            argument1 = (Identification*)expressions[0]->getClone();
            argument2 = (List*)expressions[1]->getResult(arguments);
        }
        catch (InterpretatorException const& exception)
        {
            delete argument1;
            delete argument2;
            throw exception;
        }

        std::vector<Data*> data;
        Number* calculate = nullptr;
        try
        {
            size_t arg2Size = argument2->getSize();
            for (size_t i = 0; i < arg2Size; i++)
            {
                std::vector<Data*> argument;
                argument.push_back((Data*)argument2->getAt(i));
                
                calculate = (Number*)argument1->getFunction()->getResult(argument);
                
                if ((double)(*calculate) != 0)
                {
                    data.push_back((Data*)argument[0]->getClone());
                }
                else
                {
                    delete calculate;
                }
                calculate = nullptr;
                argument.clear();
                
            }
        }
        catch (InterpretatorException const& exception)
        {
            size_t dataSize = data.size();
            for (size_t i = 0; i < dataSize; i++)
            {
                delete data[i];
            }

            throw exception;
        }

        List* result = new List(data);

        delete argument1;
        delete argument2;
        data.clear();

        return result;
    }

    void FilterFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("FilterFunction can only have 2 arguments!!!");
        }

        if (!expression)
        {
            throw FunctionException("FilterFunction can not have nullptr argument!!!");
        }
        else if (expression->getResultType().find("Variable") != std::string::npos)
        {
            return;
        }
        else if (index == 0 && expression->exprType().find("Identification") != std::string::npos && ((Core::Identification*)expression)->getFunction()->getResultType().find("Number") != std::string::npos && ((Core::Identification*)expression)->getFunction()->maxVariableIndex() == 0)
        {
            return;
        }
        else if (index == 1 && expression->getResultType().find("List") != std::string::npos)
        {
            return;
        }
        else
        {
            throw FunctionException("FilterFunction accept as first argument identification of function with one argument with hashtag zero and as second argument accepts list of numbers!!!");
        }
    }
}

#endif