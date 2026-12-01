#ifndef __EQ_FUNCTION_H_
#define __EQ_FUNCTION_H_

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

    class EqFunction : public Function
    {
    public:
        EqFunction() = default;
        EqFunction(EqFunction const& otherFunction) = default;
        EqFunction(EqFunction&& otherFunction) noexcept = default;
        ~EqFunction() noexcept = default;

        EqFunction& operator=(EqFunction const& otherFunction) = default;
        EqFunction& operator=(EqFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual EqFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    }; 
}

#endif