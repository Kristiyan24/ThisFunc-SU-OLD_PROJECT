#ifndef __VARIABLE_H_
#define __VARIABLE_H_

#include <iostream>
#include <new>

#include "../Expression/Expression.h"
#include "../Data/Data.h"

namespace Core
{
    class Variable : public Expression
    {
    public:
        Variable(size_t number);
        Variable(size_t number, Expression* expression);
        Variable(Variable const& otherVariable) = delete;
        Variable(Variable&& otherVariable) noexcept = delete;
        virtual ~Variable() noexcept = default;

        Variable& operator=(Variable const& otherVariable) = delete;
        Variable& operator=(Variable&& otherVariable) noexcept = delete;

        friend bool operator==(Variable const& lhs, Variable const& rhs);
        friend bool operator!=(Variable const& lhs, Variable const& rhs);
        friend bool operator< (Variable const& lhs, Variable const& rhs);
        friend bool operator> (Variable const& lhs, Variable const& rhs);
        friend bool operator<=(Variable const& lhs, Variable const& rhs);
        friend bool operator>=(Variable const& lhs, Variable const& rhs);
        
        operator size_t() const;
        
        void setExpression(Expression* otherExpression);
        Expression const* getExpression() const;
                
        virtual Variable* getClone() const override;
        virtual std::string exprType() const override;
        virtual Expression* getResult(SyntaxTree* tree) const override;

        virtual void output(std::ostream& out) const override;

    private:
        size_t number;
        Expression* expression;
    };
}

#endif