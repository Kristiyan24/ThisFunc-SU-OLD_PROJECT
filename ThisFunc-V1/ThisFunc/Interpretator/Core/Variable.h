#ifndef __SOLVER_VARIABLE_H_
#define __SOLVER_VARIABLE_H_

#include <iostream>
#include <new>

#include "Data.h"

namespace Core
{
    class Variable : public Data
    {
    public:
        Variable(std::string const& name);
        Variable(Variable const& otherVariable);
        Variable(Variable&& otherVariable) noexcept;
        virtual ~Variable() noexcept = default;

        Variable& operator=(Variable const& otherVariable);
        Variable& operator=(Variable&& otherVariable) noexcept;

        virtual Expression* getClone() const override;
        
        std::string getName() const;
        size_t getIndex() const;

        virtual std::string dataType() const override;
        virtual Data* getResult(std::vector<Data*> const& arguments) const override;

    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(Variable const& otherVariable);
        void Move(Variable&& otherVariable) noexcept;

    private:
        std::string name;
    };

    Variable::Variable(std::string const& name) : name(name)
    {

    }

    Variable::Variable(Variable const& otherVariable)
    {
        this->Copy(otherVariable);
    }

    Variable::Variable(Variable&& otherVariable) noexcept
    {
        this->Move(std::move(otherVariable));
    }

    Variable& Variable::operator=(Variable const& otherVariable)
    {
        if (this != &otherVariable)
        {
            this->Copy(otherVariable);
        }
        return *this;
    }

    Variable& Variable::operator=(Variable&& otherVariable) noexcept
    {
        if (this != &otherVariable)
        {
            this->Move(std::move(otherVariable));
        }
        return *this;
    }


    void Variable::Copy(Variable const& otherVariable)
    {
        this->name = otherVariable.name;
    }

    void Variable::Move(Variable&& otherVariable) noexcept
    {
        this->name = std::move(otherVariable.name);
    }

    Expression* Variable::getClone() const
    {
        return new Variable(*this);
    }

    std::string Variable::getName() const
    {
        return this->name;
    }

    size_t Variable::getIndex() const
    {
        size_t index = 0;
        for (size_t i = 0; i < this->name.size(); i++)
        {
            if (isdigit(name[i]))
            {
                index *= 10;
                index += name[i] - '0';
            }
        }
        return index;
    }

    std::string Variable::dataType() const
    {
        return "Variable";
    }

    Data* Variable::getResult(std::vector<Data*> const& arguments) const
    {
        if (arguments.size() == 0)
        {
            throw CoreException("Can not get result because of unseted arguments!!!");
        }

        size_t index = getIndex();

        if (index >= arguments.size())
        {
            throw CoreException("Can not get result because of unseted arguments!!!");
        }

        if (arguments[index]->getResultType().find("Variable") != std::string::npos)
        {
            throw DataException("Variable can not have value that is variable!!!");
        }

        Data* result = (Data*)arguments[index]->getClone();

        return result;
    }
    
    void Variable::output(std::ostream& out) const
    {
        out << this->name;
    }
}

#endif