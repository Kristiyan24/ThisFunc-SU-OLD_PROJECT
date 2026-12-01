#ifndef __NAND_FUNCTION_H_
#define __NAND_FUNCTION_H_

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

    class NandFunction : public Function
    {
    public:
        NandFunction() = default;
        NandFunction(NandFunction const& otherFunction) = default;
        NandFunction(NandFunction&& otherFunction) noexcept = default;
        ~NandFunction() noexcept = default;

        NandFunction& operator=(NandFunction const& otherFunction) = default;
        NandFunction& operator=(NandFunction&& otherFunction) noexcept = default;
        
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual NandFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif