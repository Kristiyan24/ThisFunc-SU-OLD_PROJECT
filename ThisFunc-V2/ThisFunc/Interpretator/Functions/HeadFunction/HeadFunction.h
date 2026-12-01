#ifndef __HEAD_FUNCTION_H_
#define __HEAD_FUNCTION_H_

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

    class HeadFunction : public Function
    {
    public:
        HeadFunction() = default;
        HeadFunction(HeadFunction const& otherFunction) = default;
        HeadFunction(HeadFunction&& otherFunction) noexcept = default;
        ~HeadFunction() noexcept = default;

        HeadFunction& operator=(HeadFunction const& otherFunction) = default;
        HeadFunction& operator=(HeadFunction&& otherFunction) noexcept = default;
       
        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;
        virtual HeadFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif