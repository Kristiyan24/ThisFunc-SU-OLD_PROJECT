#include "PowFunction.h"

namespace Functions
{
    std::string PowFunction::getName() const
    {
        return "PowFunction";
    }

    std::string PowFunction::getTrigger() const
    {
        return "pow";
    }

    PowFunction* PowFunction::getClone() const
    {
        return new PowFunction(*this);
    }
        
    Result* PowFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("PowFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("PowFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("PowFunction can not be calculated because first argument is not a number!!!");
        }

        double result = std::pow((*number1), (*number2));

        return new Number(result);
    }
}