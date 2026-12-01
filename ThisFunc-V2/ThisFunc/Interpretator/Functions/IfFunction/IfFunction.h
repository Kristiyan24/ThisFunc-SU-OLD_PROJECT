#ifndef __IF_FUNCTION_H_
#define __IF_FUNCTION_H_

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

    class IfFunction : public Function
    {
    public:
        IfFunction() = default;
        IfFunction(IfFunction const& otherFunction) = default;
        IfFunction(IfFunction&& otherFunction) noexcept = default;
        ~IfFunction() noexcept = default;

        IfFunction& operator=(IfFunction const& otherFunction) = default;
        IfFunction& operator=(IfFunction&& otherFunction) noexcept = default;

        virtual std::string getName() const override;
        virtual std::string getTrigger() const override;

        virtual IfFunction* getClone() const override;
        virtual Expression* getResult(SyntaxTree* tree) const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const override;
    };
}

#endif