#include "EqFunction.h"

namespace Functions
{
    std::string EqFunction::getName() const
    {
        return "EqFunction";
    }

    std::string EqFunction::getTrigger() const
    {
        return "eq";
    }

    EqFunction* EqFunction::getClone() const
    {
        return new EqFunction(*this);
    }

    Result* EqFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("EqFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("EqFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("EqFunction can not be calculated because first argument is not a number!!!");
        }

        double result = ((*number1) == (*number2)) ? 1 : 0;

        return new Number(result);
    }
}