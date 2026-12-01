#include "DivFunction.h"

namespace Functions
{
    std::string DivFunction::getName() const
    {
        return "DivFunction";
    }

    std::string DivFunction::getTrigger() const
    {
        return "div";
    }

    DivFunction* DivFunction::getClone() const
    {
        return new DivFunction(*this);
    }
        
    Result* DivFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("DivFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("DivFunction can not be calculated because first argument is not a number!!!");
        }
        
        if (!number2)
        {
            throw FunctionException("DivFunction can not be calculated because first argument is not a number!!!");
        }

        if ((double)(*number2) == 0)
        {
            throw FunctionException("DivFunction can not divide on zero!!!");
        }

        return new Number((*number1) / (*number2));
    }
}