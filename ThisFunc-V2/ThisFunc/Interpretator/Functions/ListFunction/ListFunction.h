#ifndef __LIST_FUNCTION_H_
#define __LIST_FUNCTION_H_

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

    class ListFunction : public Function
    {
    public:
        ListFunction() = default;
        ListFunction(ListFunction const& otherFunction) = default;
        ListFunction(ListFunction&& otherFunction) noexcept = default;
        ~ListFunction() noexcept = default;

        ListFunction& operator=(ListFunction const& otherFunction) = default;
        ListFunction& operator=(ListFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual ListFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif