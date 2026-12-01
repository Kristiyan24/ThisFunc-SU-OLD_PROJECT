#ifndef __IDENTIFICATION_H_
#define __IDENTIFICATION_H_

#include <iostream>
#include <new>

#include "Data.h"
#include "Function.h"

namespace Core
{
    class Identification : public Data
    {
    public:
        Identification(Function* function);
        Identification(Identification const& otherIdentification);
        Identification(Identification&& otherIdentification) noexcept;
        virtual ~Identification() noexcept;

        Identification& operator=(Identification const& otherIdentification);
        Identification& operator=(Identification&& otherIdentification) noexcept;

        Function const* getFunction() const;

        virtual Expression* getClone() const override;

        virtual std::string dataType() const override;
        virtual Data* getResult(std::vector<Data*> const& arguments) const override;
        virtual std::string getResultType() const override;

    protected:
        virtual void output(std::ostream& out) const override;

    protected:
        void Copy(Identification const& otherIdentification);
        void Move(Identification&& otherIdentification) noexcept;
        void Free() noexcept;

    private:
        Function* function;
    };

    Identification::Identification(Function* function)
    {
        if (!function)
        {
            throw CoreException("Identification can not have nullptr function!!!");
        }

        this->function = function;
    }

    Identification::Identification(Identification const& otherIdentification)
    {
        this->Copy(otherIdentification);
    }

    Identification::Identification(Identification&& otherIdentification) noexcept
    {
        this->Move(std::move(otherIdentification));
    }

    Identification::~Identification() noexcept
    {
        this->Free();
    }

    Identification& Identification::operator=(Identification const& otherIdentification)
    {
        if (this != &otherIdentification)
        {
            this->Free();
            this->Copy(otherIdentification);
        }
        return *this;
    }

    Identification& Identification::operator=(Identification&& otherIdentification) noexcept
    {
        if (this != &otherIdentification)
        {
            this->Move(std::move(otherIdentification));
        }
        return *this;
    }

    Function const* Identification::getFunction() const
    {
        return this->function;
    }

    Expression* Identification::getClone() const
    {
        return new Identification(*this);
    }

    std::string Identification::dataType() const
    {
        return std::string("Identification");
    }

    Data* Identification::getResult(std::vector<Data*> const& arguments) const
    {
        return new Identification(*this);
    }

    std::string Identification::getResultType() const
    {
        return this->function->exprType();
    }

    void Identification::output(std::ostream& out) const
    {
        out << *this->function;
    }

    void Identification::Copy(Identification const& otherIdentification)
    {
        this->function = (Function*)otherIdentification.function->getClone();
    }

    void Identification::Move(Identification&& otherIdentification) noexcept
    {
        this->function = otherIdentification.function;
        otherIdentification.function = nullptr;
    }

    void Identification::Free() noexcept
    {
        delete this->function;
    }
}

#endif