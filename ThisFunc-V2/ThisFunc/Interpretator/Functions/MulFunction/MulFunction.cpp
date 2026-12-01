#include "MulFunction.h"

namespace Functions
{       
    std::string MulFunction::getName() const
    {
        return "MulFunction";
    }

    std::string MulFunction::getTrigger() const
    {
        return "mul";
    }

    MulFunction* MulFunction::getClone() const
    {
        return new MulFunction(*this);
    }
        
    Result* MulFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("MulFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("MulFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("MulFunction can not be calculated because first argument is not a number!!!");
        }

        double result = (*number1) * (*number2);

        return new Number(result);
    }
}
