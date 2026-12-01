#ifndef __VOID_H_
#define __VOID_H_

#include <iostream>
#include <new>

#include "../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;
    using DataException = Exceptions::DataException;

    class Void : public Data
    {
    public:
        Void() = default;
        Void(Void&& otherVoid) noexcept = default;
        ~Void() noexcept = default;

        Void& operator=(Void const& otherVoid) = default;
        Void& operator=(Void&& otherVoid) noexcept = default;

        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const;
        
        virtual Expression* getClone() const override;
        virtual std::string dataType() const override;

    };

    Data* Void::getResult(std::vector<Data*> const& arguments) const
    {
        return new Void();
    }

    Core::Expression* Void::getClone() const
    {
        return new Void();
    }

    std::string Void::dataType() const
    {
        return "Void";
    }   
}
#endif