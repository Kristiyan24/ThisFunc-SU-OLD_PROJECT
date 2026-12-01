#ifndef __REAL_NUMBER_H_
#define __REAL_NUMBER_H_

#include <iostream>
#include <new>

#include "../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;
    using DataException = Exceptions::DataException;

    class Number : public Data
    {
    public:
        Number();
        Number(double number);
        Number(Number const& otherNumber);
        Number(Number&& otherNumber) noexcept;
        ~Number() noexcept = default;

        Number& operator=(Number const& otherNumber);
        Number& operator=(Number&& otherNumber) noexcept;
        virtual Expression* getClone() const override;
        
        virtual std::string dataType() const override;

        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const;
        
        operator double() const;
        
    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(Number const& otherNumber);
        void Move(Number&& otherNumber) noexcept;

    private:
        double number;
    };

    Number::Number() : number(0)
    {

    }

    Number::Number(double number) : number(number)
    {

    }

    Number::Number(Number const& otherNumber)
    {
        this->Copy(otherNumber);
    }

    Number::Number(Number&& otherNumber) noexcept
    {
        this->Move(std::move(otherNumber));
    }

    Number& Number::operator=(Number const& otherNumber)
    {
        if (this != &otherNumber)
        {
            this->Copy(otherNumber);
        }
        return *this;
    }

    Number& Number::operator=(Number&& otherNumber) noexcept
    {
        if (this != &otherNumber)
        {
            this->Move(std::move(otherNumber));
        }
        return *this;
    }

    Core::Expression* Number::getClone() const
    {
        return new Number(*this);
    }

    std::string Number::dataType() const
    {
        return "Number";
    }

    void Number::output(std::ostream& out) const
    {
        out << this->number;
    }

    Number::operator double() const
    {
        return this->number;
    }

    Data* Number::getResult(std::vector<Data*> const& arguments) const
    {
        return new Number(*this);
    }

    void Number::Copy(Number const& otherNumber)
    {
        this->number = otherNumber.number;
    }

    void Number::Move(Number&& otherNumber) noexcept
    {
        this->number = otherNumber.number;
    }
}

#endif