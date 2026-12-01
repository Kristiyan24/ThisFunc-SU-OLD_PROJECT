#ifndef __MUL_FUNCTION_H_
#define __MUL_FUNCTION_H_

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

    class MulFunction : public Function
    {
    public:
        MulFunction() = default;
        MulFunction(MulFunction const& otherFunction) = default;
        MulFunction(MulFunction&& otherFunction) noexcept = default;
        ~MulFunction() noexcept = default;

        MulFunction& operator=(MulFunction const& otherFunction) = default;
        MulFunction& operator=(MulFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual MulFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif