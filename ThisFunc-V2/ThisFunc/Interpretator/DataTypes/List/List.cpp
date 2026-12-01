#include "List.h"


namespace DataTypes
{
    List::List(List const& otherList)
    {
        Copy(otherList);
    }

    List::List(List&& otherList) noexcept
    {
        Move(std::move(otherList));
    }

    List& List::operator=(List const& otherList)
    {
        if (this != &otherList)
        {
            Free();
            Copy(otherList);
        }
        return *this;
    }

    List& List::operator=(List&& otherList) noexcept
    {
        if (this != &otherList)
        {
            Free();
            Move(std::move(otherList));
        }
        return *this;
    }

    List::~List() noexcept
    {
        Free();
    }

    Expression const* List::getAt(size_t index) const
    {
        if (index >= data.size())
        {
            throw DataException("List does not have that much elements in it!!!");
        }

        return data[index];
    }

    Expression const* List::getFirst() const
    {
        return data.front();
    }

    Expression const* List::getLast() const
    {
        return data.back();
    }

    void List::addAt(size_t index, Expression* otherData)
    {
        if (index > data.size())
        {
            throw DataException("List does not have that much elements in it!!!");
        }

        data.insert(data.begin() + index, otherData);
    }

    void List::addFirst(Expression* otherData)
    {
        data.insert(data.begin() + 0, otherData);
    }

    void List::addLast(Expression* otherData)
    {
        data.push_back(otherData);
    }

    Expression* List::removeAt(size_t index)
    {
        Data* removed = (Data*)getAt(index);
        data.erase(data.begin() + index);
        return removed;
    }

    Expression* List::removeFirst()
    {
        return removeAt(0);
    }

    Expression* List::removeLast()
    {
        return removeAt(getSize() - 1);
    }

    std::size_t List::getSize() const
    {
        return data.size();
    }

    bool List::isEmpty() const
    {
        return data.empty();
    }

    std::string List::dataType() const
    {
        return "List";
    }

    List* List::getClone() const
    {
        return new List(*this);
    }

    void List::Copy(List const& otherList)
    {
        data = otherList.data;
    }

    void List::Move(List&& otherList) noexcept
    {
        data = std::move(otherList.data);
    }

    void List::Free() noexcept
    {
        for (Expression* expression : data)
        {
            delete expression;
        }
    }

    void List::output(std::ostream& out) const
    {
        if (isEmpty()) {
            out << "[ ]";
            return;
        }

        out << "[";
        size_t count = getSize();
        for (size_t i = 0; i < count - 1; i++)
        {
            out << *data[i] << ", ";
        }
        out << *data[count- 1] << "]";
    }

}