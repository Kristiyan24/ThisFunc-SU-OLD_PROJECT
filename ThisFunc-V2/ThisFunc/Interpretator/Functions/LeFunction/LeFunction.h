#ifndef __LE_FUNCTION_H_
#define __LE_FUNCTION_H_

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

    class LeFunction : public Function
    {
    public:
        LeFunction() = default;
        LeFunction(LeFunction const& otherFunction) = default;
        LeFunction(LeFunction&& otherFunction) noexcept = default;
        ~LeFunction() noexcept = default;

        LeFunction& operator=(LeFunction const& otherFunction) = default;
        LeFunction& operator=(LeFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual LeFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif