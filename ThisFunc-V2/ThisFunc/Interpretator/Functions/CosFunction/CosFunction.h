#ifndef __COS_FUNCTION_H_
#define __COS_FUNCTION_H_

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

    class CosFunction : public Function
    {
    public:
        CosFunction() = default;
        CosFunction(CosFunction const& otherFunction) = default;
        CosFunction(CosFunction&& otherFunction) noexcept = default;
        ~CosFunction() noexcept = default;

        CosFunction& operator=(CosFunction const& otherFunction) = default;
        CosFunction& operator=(CosFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual CosFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif