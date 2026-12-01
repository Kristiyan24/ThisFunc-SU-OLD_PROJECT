#include "FilterFunction.h"

namespace Functions
{
    std::string FilterFunction::getName() const
    {
        return "FilterFunction";
    }

    std::string FilterFunction::getTrigger() const
    {
        return "filter";
    }

    FilterFunction* FilterFunction::getClone() const
    {
        return new FilterFunction(*this);
    }

    Result* FilterFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("FilterFunction requires two arguments!!!");
        }

        FunctionData* functionData = dynamic_cast<FunctionData*>(arguments[0]);
        List* list = dynamic_cast<List*>(arguments[1]);

        if (!functionData)
        {
            throw FunctionException("FilterFunction can not be calculated because first argument is not a function name!!!");
        }

        if (!list)
        {
            throw FunctionException("FilterFunction can not be calculated because first argument is not a list!!!");
        }

        List* result = new List();

        size_t count = list->getSize();
        for (size_t i = 0; i < count; i++)
        {
            Expression* element = (Expression*)list->getAt(i);
            Number* calculate = (Number*)functionData->getFunction()->getResult({ element });
            if ((*calculate) != 0)
            {
                result->addLast(element->getClone());
            }
            delete calculate;
        }

        return result;
    }
}