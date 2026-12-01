#ifndef __FUNCTION_H_
#define __FUNCTION_H_

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <new>
#include <map>

#include "../Data/Data.h"

namespace Core
{
    using Argument = Core::Expression;
    using Result = Core::Expression;

    class Function : public Expression
    {
    public:
        Function() = default;
        Function(Function const& otherFunction) = default;
        Function(Function&& otherFunction) noexcept = default;
        virtual ~Function() noexcept = default;

        Function& operator=(Function const& otherFunction) = default;
        Function& operator=(Function&& otherFunction) noexcept = default;

        virtual Function* getClone() const = 0;
        virtual std::string getName() const = 0;
        virtual std::string getTrigger() const = 0;
        virtual std::string exprType() const override;

        virtual Expression* getResult(SyntaxTree* tree) const override;
        virtual Result* getResult(std::vector<Argument*> const& arguments) const = 0;

        virtual void output(std::ostream& out) const override;
    };
}

#endif