#ifndef __LIST_H_
#define __LIST_H_

#include <iostream>
#include <vector>
#include <new>

#include "../../Core/Core.h"
#include "../../Exceptions/DataException.h"

namespace DataTypes
{
    using Data = Core::Data;
    using Expression = Core::Expression;
    using DataException = Exceptions::DataException;

    class List : public Data
    {
    public:
        List() = default;
        List(List const& otherList);
        List(List&& otherList) noexcept;
        ~List() noexcept;

        List& operator=(List const& otherList);
        List& operator=(List&& otherList) noexcept;

        virtual List* getClone() const override;
        virtual std::string dataType() const override;
        
        Expression const* getAt(size_t index) const;
        Expression const* getFirst() const;
        Expression const* getLast() const;

        void addAt(size_t index, Expression* data);
        void addFirst(Expression* data);
        void addLast(Expression* data);

        Expression* removeAt(size_t index);
        Expression* removeFirst();
        Expression* removeLast();

        std::size_t getSize() const;

        bool isEmpty() const;

        void output(std::ostream& out) const override;

    protected:
        void Copy(List const& otherList);
        void Move(List&& otherList) noexcept;
        void Free() noexcept;

    private:
        std::vector<Expression*> data;
    };
}


#endif