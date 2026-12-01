#ifndef __SIN_FUNCTION_H_
#define __SIN_FUNCTION_H_

#include <iostream>
#include <new>

#include "../../Core/Core.h"
#include "../../DataTypes/DataTypes.h"
#include "../../Exceptions/Exceptions.h"

namespace Functions
{
    using namespace Core;
    using namespace DataTypes;
    using namespace Exceptions;

    class SinFunction : public Function
    {
    public:
        SinFunction() = default;
        SinFunction(SinFunction const& otherFunction) = default;
        SinFunction(SinFunction&& otherFunction) noexcept = default;
        ~SinFunction() noexcept = default;

        SinFunction& operator=(SinFunction const& otherFunction) = default;
        SinFunction& operator=(SinFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual SinFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif