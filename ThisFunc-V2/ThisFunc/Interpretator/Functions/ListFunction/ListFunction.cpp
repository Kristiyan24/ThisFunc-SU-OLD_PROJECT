#include "ListFunction.h"

namespace Functions
{
    std::string ListFunction::getName() const
    {
        return "ListFunction";
    }

    std::string ListFunction::getTrigger() const
    {
        return "list";
    }

    ListFunction* ListFunction::getClone() const
    {
        return new ListFunction(*this);
    }

    Result* ListFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        std::vector<Number*> numbers;
        for (Argument* argument : arguments)
        {
            Number* number = dynamic_cast<Number*>(argument);
            if (!number) {
                numbers.clear();
                throw FunctionException("ListFunction can not be calculated because there is an argument which is not a number!!!");
            }
            numbers.push_back(number);
        }

        List* result = new List();

        for (Number* number : numbers)
        {
            result->addLast(number->getClone());
        }

        return result;
    }
}