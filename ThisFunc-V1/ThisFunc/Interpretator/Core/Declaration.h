#ifndef __DECLARATION_H_
#define __DECLARATION_H_

#include <iostream>
#include <new>

#include "Function.h"
#include "Expression.h"
#include "Data.h"

namespace Core
{
    class Declaration : public Function
    {
    public:
        Declaration(std::string const& name, Expression* expression);
        Declaration(Declaration const& otherDeclaration);
        Declaration(Declaration&& otherDeclaration) noexcept;
        virtual ~Declaration() noexcept;

        Declaration& operator=(Declaration const& otherDeclaration);
        Declaration& operator=(Declaration&& otherDeclaration) noexcept;
        
        virtual Expression* getClone() const override;
        
        virtual std::string exprType() const override;
        virtual std::string trigger() const override;
        
        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const override;
        virtual std::string getResultType() const override;
        
        Expression const* getExpression() const;

    protected:
        virtual void checkExpression(size_t index, Expression const* expression) const override;
        virtual void checkExpressionsCount(size_t count) const override;

    protected:
        virtual void output(std::ostream& out) const override;
    protected:
        void Copy(Declaration const& otherDeclaration);
        void Move(Declaration&& otherDeclaration) noexcept;
        void Free() noexcept;

    private:
        std::string name;
    };

    Declaration::Declaration(std::string const& trigger, Expression* expression)
    {
        this->name = trigger;
        this->addExpression(expression);
    }

    Declaration::Declaration(Declaration const& otherDeclaration) : Function(otherDeclaration)
    {
        this->Copy(otherDeclaration);
    }

    Declaration::Declaration(Declaration&& otherDeclaration) noexcept
    {
        this->Move(std::move(otherDeclaration));
    }

    Declaration::~Declaration() noexcept
    {
        this->Free();
    }

    Declaration& Declaration::operator=(Declaration const& otherDeclaration)
    {
        if (this != &otherDeclaration)
        {
            Function::operator=(otherDeclaration);
            this->Free();
            this->Copy(otherDeclaration);
        }
        return *this;
    }

    Declaration& Declaration::operator=(Declaration&& otherDeclaration) noexcept
    {
        if (this != &otherDeclaration)
        {
            Function::operator=(std::move(otherDeclaration));
            this->Move(std::move(otherDeclaration));
        }
        return *this;
    }

    void Declaration::Copy(Declaration const& otherDeclaration)
    {
        this->name = otherDeclaration.name;
    }

    void Declaration::Move(Declaration&& otherDeclaration) noexcept
    {
        this->name = std::move(otherDeclaration.name);
    }

    void Declaration::Free() noexcept
    {
        this->name.clear();
    }

    Expression* Declaration::getClone() const
    {
        return new Declaration(*this);
    }

    std::string Declaration::exprType() const
    {
        return "Declaration";
    }

    std::string Declaration::trigger() const
    {
        return this->name;
    }

    std::string Declaration::getResultType() const
    {
        return getExpression()->getResultType();
    }

    Data* Declaration::getResult(std::vector<Data*> const& arguments) const
    {
        Expression const* expression = getExpression();
        checkExpression(0, expression);
        return expression->getResult(arguments);
    }
    
    void Declaration::checkExpression(size_t index, Expression const* expression) const
    {
        if (index > 0)
        {
            throw CoreException("Declaration can not have multiple expressions in it!!!");
        }

        if (!expression)
        {
            throw CoreException("Declaration can not have one expression!!!");
        }

        if (expression->getResultType().find("Variable") != std::string::npos)
        {
            throw CoreException("Declaration of variable is not allow!!!");
        }
    }

    void Declaration::checkExpressionsCount(size_t count) const
    {
        if (count != 1)
        {
            throw FunctionException("Declaration must have only one expression in it!!!");
        }
    }

    void Declaration::output(std::ostream& out) const
    {
        out << *getExpression();
    }

    Expression const* Declaration::getExpression() const
    {
        return Function::getExpression(0);
    }
}

#endif