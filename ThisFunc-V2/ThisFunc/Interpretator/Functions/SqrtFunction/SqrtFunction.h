#ifndef __SQRT_FUNCTION_H_
#define __SQRT_FUNCTION_H_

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

    class SqrtFunction : public Function
    {
    public:
        SqrtFunction() = default;
        SqrtFunction(SqrtFunction const& otherFunction) = default;
        SqrtFunction(SqrtFunction&& otherFunction) noexcept = default;
        ~SqrtFunction() noexcept = default;

        SqrtFunction& operator=(SqrtFunction const& otherFunction) = default;
        SqrtFunction& operator=(SqrtFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual SqrtFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif