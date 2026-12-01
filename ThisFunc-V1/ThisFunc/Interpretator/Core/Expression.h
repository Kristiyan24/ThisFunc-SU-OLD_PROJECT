#ifndef __EXPRESSION_H_
#define __EXPRESSION_H_

#include <iostream>
#include <new>
#include <vector>

#include "../Exceptions/Exceptions.h"

namespace Core
{
    using namespace Exceptions;

    class Data;

    class Expression
    {
    public:
        Expression() = default;
        Expression(Expression const& otherExpression) = delete;
        Expression(Expression&& otherExpression) noexcept = delete;
        virtual ~Expression() noexcept = default;

        Expression& operator=(Expression const& otherExpression) = delete;
        Expression& operator=(Expression&& otherExpression) noexcept = delete;

        friend std::ostream& operator<<(std::ostream& os, Expression const& otherExpression);
        friend std::istream& operator>>(std::istream& is, Expression& otherExpression);
        
        virtual Expression* getClone() const = 0;

        virtual std::string exprType() const = 0;
        
        virtual Data* getResult(std::vector<Data*> const& arguments = {}) const = 0;
        virtual std::string getResultType() const = 0;

    protected:
        virtual void output(std::ostream& out) const { };
        virtual void input(std::istream& in) { }
    };

    std::ostream& operator<<(std::ostream& os, Expression const& otherExpression)
    {
        otherExpression.output(os);
        return os;
    }

    std::istream& operator>>(std::istream& is, Expression& otherExpression)
    {
        otherExpression.input(is);
        return is;
    }
}


#endif