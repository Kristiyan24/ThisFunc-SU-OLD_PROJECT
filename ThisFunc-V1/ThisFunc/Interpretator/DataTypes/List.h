#ifndef __LIST_H_
#define __LIST_H_

#include <iostream>
#include <vector>
#include <new>

#include "../Core/Core.h"

namespace DataTypes
{
    using Data = Core::Data;
    using DataException = Exceptions::DataException;

    class List : public Data
    {
    public:
        List(std::vector<Data*> data);
        List(List const& otherList);
        List(List&& otherList) noexcept;
        ~List() noexcept;
        
        List& operator=(List const& otherList);
        List& operator=(List&& otherList) noexcept;
        
        virtual Expression* getClone() const override;
        virtual std::string dataType() const override;
        
        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const override;

        Data const* getAt(size_t index) const;
        Data const* getFirst() const;
        Data const* getLast() const;

        void addAt(size_t index, Data* data);
        void addFirst(Data* data);
        void addLast(Data* data);

        Data* removeAt(size_t index);
        Data* removeFirst();
        Data* removeLast();

        std::size_t getSize() const;


    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(List const& otherList);
        void Move(List&& otherList) noexcept;
        void Free() noexcept;

    private:
        std::vector<Data*> data;
    };

    List::List(std::vector<Data*> data) : data(data)
    {

    }

    List::List(List const& otherList)
    {
        this->Copy(otherList);
    }

    List::List(List&& otherList) noexcept
    {
        this->Move(std::move(otherList));
    }

    List::~List() noexcept
    {
        this->Free();
    }

    Data const* List::getAt(size_t index) const
    {
        if (index >= this->data.size())
        {
            throw DataException("List does not have that much elements in it!!!");
        }
        
        return this->data[index];
    }

    Data const* List::getFirst() const
    {
        return getAt(0);
    }

    Data const* List::getLast() const
    {
        return getAt(getSize() - 1);
    }

    void List::addAt(size_t index, Data* data)
    {
        if (index >= this->data.size())
        {
            throw DataException("List does not have that much elements in it!!!");
        }

        this->data.insert(this->data.begin() + index, data);
    }

    void List::addFirst(Data* data)
    {
        addAt(0, data);
    }

    void List::addLast(Data* data)
    {
        addAt(getSize() - 1, data);
    }

    Core::Data* List::removeAt(size_t index)
    {   
        Data* removed = (Data*)getAt(index);
        this->data.erase(this->data.begin() + index);
        return removed;
    }

    Data* List::removeFirst()
    {
        return removeAt(0);
    }

    Data* List::removeLast()
    {
        return removeAt(getSize() - 1);
    }

    std::size_t List::getSize() const
    {
        return this->data.size();
    }

    std::string List::dataType() const
    {
        return "List";
    }

    Data* List::getResult(std::vector<Data*> const& arguments) const
    {
        return new List(*this);
    }

    Core::Expression* List::getClone() const
    {
        return new List(*this);
    }

    void List::output(std::ostream& out) const
    {
        out << "[";
        size_t size = getSize();
        if (size != 0)
        {
            for (size_t i = 0; i < size - 1; i++)
            {
                Expression* expression = data[i];
                out << *expression;
                out << ", ";
            }
            out << *data[size - 1];
        }
        else
        {
            out << " ";
        }
        out << "]";
    }

    List& List::operator=(List const& otherList)
    {
        if (this != &otherList)
        {
            this->Free();
            this->Copy(otherList);
        }
        return *this;
    }

    List& List::operator=(List&& otherList) noexcept
    {
        if (this != &otherList)
        {
            this->Free();
            this->Move(std::move(otherList));
        }
        return *this;
    }

    void List::Copy(List const& otherList)
    {
        this->data = otherList.data;
    }

    void List::Move(List&& otherList) noexcept
    {
        this->data = std::move(otherList.data);
    }

    void List::Free() noexcept
    {
        std::size_t size = this->data.size();
        for (size_t i = 0; i < size; i++)
        {
            delete this->data[i];
        }
    }
}

#endif