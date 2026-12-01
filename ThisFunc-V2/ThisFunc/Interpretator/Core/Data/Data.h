#ifndef __DATA_H_
#define __DATA_H_

#include <iostream>
#include <new>

#include "../Expression/Expression.h"

namespace Core
{
    class Data : public Expression
    {
    public:
        Data() = default;
        Data(Data const& otherData) = default;
        Data(Data&& otherData) noexcept = default;
        virtual ~Data() noexcept = default;

        Data& operator=(Data const& otherData) = default;
        Data& operator=(Data&& otherData) noexcept = default;

        virtual Data* getClone() const = 0;
        virtual std::string dataType() const = 0;
        virtual std::string exprType() const override;
        virtual Expression* getResult(SyntaxTree* tree) const override;
    };
}


#endif