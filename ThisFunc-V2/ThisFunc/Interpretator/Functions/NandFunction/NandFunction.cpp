#include "NandFunction.h"

namespace Functions
{    
    std::string NandFunction::getName() const
    {
        return "NandFunction";
    }

    std::string NandFunction::getTrigger() const
    {
        return "nand";
    }

    NandFunction* NandFunction::getClone() const
    {
        return new NandFunction(*this);
    }
        
    Result* NandFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 2)
        {
            throw FunctionException("NandFunction requires two arguments!!!");
        }

        Number* number1 = dynamic_cast<Number*>(arguments[0]);
        Number* number2 = dynamic_cast<Number*>(arguments[1]);

        if (!number1)
        {
            throw FunctionException("NandFunction can not be calculated because first argument is not a number!!!");
        }

        if (!number2)
        {
            throw FunctionException("NandFunction can not be calculated because first argument is not a number!!!");
        }

        double result = !(*number1) || !(*number2);

        return new Number(result);
    }
}