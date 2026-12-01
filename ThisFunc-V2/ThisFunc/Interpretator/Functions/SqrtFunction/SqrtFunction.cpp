#include "SqrtFunction.h"

namespace Functions
{
    std::string SqrtFunction::getName() const
    {
        return "SqurtFunction";
    }

    std::string SqrtFunction::getTrigger() const
    {
        return "sqrt";
    }

    SqrtFunction* SqrtFunction::getClone() const
    {
        return new SqrtFunction(*this);
    }
   
    Result* SqrtFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 1)
        {
            throw FunctionException("DivFunction requires one argument!!!");
        }

        Number* number = dynamic_cast<Number*>(arguments[0]);
        if (!number) {
            throw FunctionException("SqrtFunction can not be calculated because the argument is not a number!!!");
        }

        double result = std::sqrt(*number);

        return new Number(result);
    }
}