#include "TailFunction.h"

namespace Functions
{
    std::string TailFunction::getName() const
    {
        return "TailFunction";
    }

    std::string TailFunction::getTrigger() const
    {
        return "tail";
    }

    TailFunction* TailFunction::getClone() const
    {
        return new TailFunction(*this);
    }

    Result* TailFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 1)
        {
            throw FunctionException("TailFunction requires one argument!!!");
        }

        List* list = dynamic_cast<List*>(arguments[0]);
        if (!list)
        {
            throw FunctionException("TailFumction can not be calculated because the argument is not a list");
        }

        List* result = new List();

        size_t count = list->getSize();
        for (size_t i = 1; i < count; i++)
        {
            result->addLast(list->getAt(i)->getClone());
        }

        return result;
    }
}