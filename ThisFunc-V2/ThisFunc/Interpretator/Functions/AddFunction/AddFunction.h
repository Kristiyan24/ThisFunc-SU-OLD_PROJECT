#ifndef __ADD_FUNCTION_H_
#define __ADD_FUNCTION_H_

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

    class AddFunction : public Function
    {
    public:
        AddFunction() = default;
        AddFunction(AddFunction const& otherFunction) = default;
        AddFunction(AddFunction&& otherFunction) noexcept = default;
        ~AddFunction() noexcept = default;

        AddFunction& operator=(AddFunction const& otherFunction) = default;
        AddFunction& operator=(AddFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override; 
        virtual std::string getTrigger() const override;
        
        virtual Function* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif