#include "Number.h"

namespace DataTypes
{
    Number::Number(double number) : number(number)
    {

    }

    std::string Number::dataType() const
    {
        return "Number";
    }

    Data* Number::getClone() const
    {
        return new Number(*this);
    }

    void Number::output(std::ostream& out) const
    {
        out << number;
    }

    Number::operator double() const
    {
        return number;
    }

}
