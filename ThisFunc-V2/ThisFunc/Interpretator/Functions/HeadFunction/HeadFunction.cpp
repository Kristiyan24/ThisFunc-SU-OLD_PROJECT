#include "HeadFunction.h"

namespace Functions
{
    std::string HeadFunction::getName() const
    {
        return "HeadFunction";
    }

    std::string HeadFunction::getTrigger() const
    {
        return "head";
    }

    HeadFunction* HeadFunction::getClone() const
    {
        return new HeadFunction(*this);
    }
        
    Result* HeadFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 1)
        {
            throw FunctionException("FilterFunction requires one argument!!!");
        }

        List* list = dynamic_cast<List*>(arguments[0]);
        if (!list) {
            throw FunctionException("HeadFunction can not be calculated beacuse first argument is not a number!!!");
        }

        if (list->getSize() == 0)
        {
            throw FunctionException("Can not get head of empty list of numbers!!!");
        }

        return list->getAt(0)->getClone();
    }
}