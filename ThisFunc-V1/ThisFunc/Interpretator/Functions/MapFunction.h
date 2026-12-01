#ifndef __MAP_FUNCTION_H_
#define __MAP_FUNCTION_H_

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

    class MapFunction : public Function
    {
    public:
        MapFunction() = default;
        MapFunction(MapFunction const& otherFunction) = default;
        MapFunction(MapFunction&& otherFunction) noexcept = default;
        ~MapFunction() noexcept = default;

        MapFunction& operator=(MapFunction const& otherFunction) = default;
        MapFunction& operator=(MapFunction&& otherFunction) noexcept = default;
        
        virtual Expression* getClone() const override;
        
        virtual std::string trigger() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;
    };
    
    Expression* MapFunction::getClone() const
    {
        return new MapFunction(*this);
    }

    std::string MapFunction::trigger() const
    {
        return "map";
    }

    void MapFunction::checkExpressionsCount(size_t count) const
    {
        if (count != 2)
        {
            throw FunctionException("MapFunction must have 2 arguments!!!");
        }
    }
    
    std::string MapFunction::getResultType() const
    {
        return "Data - List";
    }
    
    Data* MapFunction::getResult(std::vector<Data*> const& arguments) const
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
                    data.push_back(calculate);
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

    void MapFunction::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 1)
        {
            throw FunctionException("MapFunction must have 2 arguments!!!");
        }
        if (!expression)
        {
            throw FunctionException("MapFunction can not have nullptr argument!!!");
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
            throw FunctionException("MapFunction accept as first argument identification of function with one argument with hashtag zero and as second argument accepts list of numbers!!!");
        }
    }
}

#endif