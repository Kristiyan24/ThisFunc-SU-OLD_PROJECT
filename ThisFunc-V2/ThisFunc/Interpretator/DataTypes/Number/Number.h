#ifndef __REAL_NUMBER_H_
#define __REAL_NUMBER_H_

#include <iostream>
#include <new>

#include "../../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;

    class Number : public Data
    {
    public:
        Number(double number = 0);
        Number(Number const& otherNumber) = default;
        Number(Number&& otherNumber) noexcept = default;
        ~Number() noexcept = default;

        Number& operator=(Number const& otherNumber) = default;
        Number& operator=(Number&& otherNumber) noexcept = default;

        operator double() const;
        
        virtual Data* getClone() const override;
        virtual std::string dataType() const override;

        virtual void output(std::ostream& out) const override;

    private:
        double number;
    };
}

#endif