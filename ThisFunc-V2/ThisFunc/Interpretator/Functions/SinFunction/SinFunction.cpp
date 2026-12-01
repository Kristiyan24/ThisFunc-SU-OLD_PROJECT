#include "SinFunction.h"

namespace Functions
{
    std::string SinFunction::getName() const
    {
        return "SinFunction";
    }

    std::string SinFunction::getTrigger() const
    {
        return "sin";
    }

    SinFunction* SinFunction::getClone() const
    {
        return new SinFunction(*this);
    }
        
    Result* SinFunction::getResult(std::vector<Argument*> const& arguments) const
    {
        if (arguments.size() != 1)
        {
            throw FunctionException("SinFunction requires one argument!!!");
        }

        Number* number = dynamic_cast<Number*>(arguments[0]);
        if (!number) {
            throw FunctionException("SinFunction can not be calculated because the argument is not a number!!!");
        }

        double const PI = 3.14159265358979323846;
        double sin = std::sin((*number) * (PI / 180.0));
        sin = std::round(sin * 10000.0) / 10000.0;
        return new Number(sin);
    }
}