#include "CosFunction.h"

namespace Functions
{          
    std::string CosFunction::getName() const
    {
        return "CosFunction";
    }

    std::string CosFunction::getTrigger() const
    {
        return "cos";
    }
        
    CosFunction* CosFunction::getClone() const
    {
        return new CosFunction(*this);
    }

    Result* CosFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 1)
        {
            throw FunctionException("CosFunction requires one argument!!!");
        }

        Number* number = dynamic_cast<Number*>(arguments[0]);
        
        if (!number) {
            throw FunctionException("CosFunction can not be calculated because the argument is not a number!!!");
        }

        double const PI = 3.14159265358979323846;
        double cos = std::cos((*number) * (PI / 180.0));
        cos = std::round(cos * 10000.0) / 10000.0;
        return new Number(cos);
    }
}