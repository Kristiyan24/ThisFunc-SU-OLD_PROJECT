#ifndef __FUNCTION_DATA_H_
#define __FUNCTION_DATA_H_

#include <iostream>
#include <new>

#include "../../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;
    using Function = Core::Function;
    using DataException = Exceptions::DataException;

    class FunctionData : public Data
    {
    public:
        FunctionData(Function* function);
        FunctionData(FunctionData const& otherData);
        FunctionData(FunctionData&& otherData) noexcept;
        ~FunctionData() noexcept;

        FunctionData& operator=(FunctionData const& otherData);
        FunctionData& operator=(FunctionData&& otherData) noexcept;

        virtual FunctionData* getClone() const override;
        virtual std::string dataType() const override;
        virtual void output(std::ostream& out) const override;

        Function const* getFunction() const;
        void setFunction(Function* otherFunction);

    private:
        Function* function;
    };
}

#endif