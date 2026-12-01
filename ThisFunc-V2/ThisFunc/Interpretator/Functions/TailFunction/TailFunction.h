#ifndef __TAIL_FUNCTION_H_
#define __TAIL_FUNCTION_H_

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

    class TailFunction : public Function
    {
    public:
        TailFunction() = default;
        TailFunction(TailFunction const& otherFunction) = default;
        TailFunction(TailFunction&& otherFunction) noexcept = default;
        ~TailFunction() noexcept = default;

        TailFunction& operator=(TailFunction const& otherFunction) = default;
        TailFunction& operator=(TailFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual TailFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif