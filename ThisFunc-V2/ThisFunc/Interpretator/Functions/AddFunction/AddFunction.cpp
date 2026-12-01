#include "AddFunction.h"

namespace Functions
{
    std::string AddFunction::getName() const 
    {
        return "AddFunction";
    }

    std::string AddFunction::getTrigger() const
    {
        return "add";
    }

    Function* AddFunction::getClone() const
    {
        return new AddFunction(*this);
    }

    Result* AddFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        double sum = 0;
        for (Argument* argument : arguments)
        {
            Number* number = dynamic_cast<Number*>(argument);
            if (!number) {
                throw FunctionException("AddFunction can not be calculated because there is an argument that is not a number!!!");
            }
            sum += (*number);
        }

        return new Number(sum);
    }

}
