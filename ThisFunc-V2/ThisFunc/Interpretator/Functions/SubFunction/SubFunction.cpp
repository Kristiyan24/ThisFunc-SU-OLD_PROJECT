#include "SubFunction.h"

namespace Functions
{
    std::string SubFunction::getName() const
    {
        return "SubFunction";
    }

    std::string SubFunction::getTrigger() const
    {
        return "sub";
    }

    SubFunction* SubFunction::getClone() const
    {
        return new SubFunction(*this);
    }
        
    Result* SubFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("SubFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("SubFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("SubFunction can not be calculated because first argument is not a number!!!");
        }

        double result = (*number1) - (*number2);

        return new Number(result);
    }
}