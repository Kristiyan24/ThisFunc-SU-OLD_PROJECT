#ifndef __FILTER_FUNCTION_H_
#define __FILTER_FUNCTION_H_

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

    class FilterFunction : public Function
    {
    public:
        FilterFunction() = default;
        FilterFunction(FilterFunction const& otherFunction) = default;
        FilterFunction(FilterFunction&& otherFunction) noexcept = default;
        ~FilterFunction() noexcept = default;

        FilterFunction& operator=(FilterFunction const& otherFunction) = default;
        FilterFunction& operator=(FilterFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual FilterFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif