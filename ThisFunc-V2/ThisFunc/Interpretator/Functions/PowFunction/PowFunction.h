#ifndef __POW_FUNCTION_H_
#define __POW_FUNCTION_H_

#include <iostream>
#include <cmath>
#include <new>

#include "../../Core/Core.h"
#include "../../DataTypes/DataTypes.h"
#include "../../Exceptions/Exceptions.h"

namespace Functions
{
    using namespace Core;
    using namespace DataTypes;
    using namespace Exceptions;

    class PowFunction : public Function
    {
    public:
        PowFunction() = default;
        PowFunction(PowFunction const& otherFunction) = default;
        PowFunction(PowFunction&& otherFunction) noexcept = default;
        ~PowFunction() noexcept = default;

        PowFunction& operator=(PowFunction const& otherFunction) = default;
        PowFunction& operator=(PowFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual PowFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif