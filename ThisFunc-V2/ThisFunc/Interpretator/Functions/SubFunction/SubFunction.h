#ifndef __SUB_FUNCTION_H_
#define __SUB_FUNCTION_H_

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

    class SubFunction : public Function
    {
    public:
        SubFunction() = default;
        SubFunction(SubFunction const& otherFunction) = default;
        SubFunction(SubFunction&& otherFunction) noexcept = default;
        ~SubFunction() noexcept = default;

        SubFunction& operator=(SubFunction const& otherFunction) = default;
        SubFunction& operator=(SubFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual SubFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif