#ifndef __SOLVER_DATA_H_
#define __SOLVER_DATA_H_

#include <iostream>
#include <new>

#include "Expression.h"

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
        
        virtual std::string exprType() const override;
        virtual std::string dataType() const = 0;

        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const = 0;
        virtual std::string getResultType() const override;
    };

    std::string Data::exprType() const
    {
        return std::string("Data") + std::string(" - ") + dataType();
    }
    
    std::string Data::getResultType() const
    {
        return exprType();
    }
}

#endif