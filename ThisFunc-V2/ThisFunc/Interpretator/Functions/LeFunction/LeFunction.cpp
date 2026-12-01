#include "LeFunction.h"

namespace Functions
{

    std::string LeFunction::getName() const
    {
        return "LeFunction";
    }

    std::string LeFunction::getTrigger() const
    {
        return "le";
    }

    LeFunction* LeFunction::getClone() const
    {
        return new LeFunction(*this);
    }
        
    Result* LeFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("LeFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("LeFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("LeFunction can not be calculated because first argument is not a number!!!");
        }

        double result = ((*number1) <= (*number2)) ? 1 : 0;

        return new Number(result);
    }
}