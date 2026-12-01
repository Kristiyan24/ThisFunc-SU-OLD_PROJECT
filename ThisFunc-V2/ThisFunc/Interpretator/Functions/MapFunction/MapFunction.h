#ifndef __MAP_FUNCTION_H_
#define __MAP_FUNCTION_H_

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

    class MapFunction : public Function
    {
    public:
        MapFunction() = default;
        MapFunction(MapFunction const& otherFunction) = default;
        MapFunction(MapFunction&& otherFunction) noexcept = default;
        ~MapFunction() noexcept = default;

        MapFunction& operator=(MapFunction const& otherFunction) = default;
        MapFunction& operator=(MapFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual MapFunction* getClone() const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif