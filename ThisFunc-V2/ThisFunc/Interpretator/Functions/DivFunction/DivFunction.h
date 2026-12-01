#ifndef __DIV_FUNCTION_H_
#define __DIV_FUNCTION_H_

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

    class DivFunction : public Function
    {
    public:
        DivFunction() = default;
        DivFunction(DivFunction const& otherFunction) = default;
        DivFunction(DivFunction&& otherFunction) noexcept = default;
        ~DivFunction() noexcept = default;

        DivFunction& operator=(DivFunction const& otherFunction) = default;
        DivFunction& operator=(DivFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;
        
        virtual DivFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif