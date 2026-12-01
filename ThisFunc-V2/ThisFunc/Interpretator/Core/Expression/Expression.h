#ifndef __EXPRESSION_H_
#define __EXPRESSION_H_

#include <iostream>
#include <new>
#include <vector>

#include "../../Exceptions/Exceptions.h"

//Forward Declaration
namespace Solvers
{
    class SyntaxNode;
    class SyntaxTree;
}

namespace Core
{
    using SyntaxNode = Solvers::SyntaxNode;
    using SyntaxTree = Solvers::SyntaxTree;
    using CoreException = Exceptions::CoreException;

    class Expression
    {
    public:
        Expression() = default;
        Expression(Expression const& otherExpression) = default;
        Expression(Expression&& otherExpression) noexcept = default;
        virtual ~Expression() noexcept = default;

        Expression& operator=(Expression const& otherExpression) = default;
        Expression& operator=(Expression&& otherExpression) noexcept = default;

        virtual std::string exprType() const = 0;
        virtual Expression* getClone() const = 0;
        virtual Expression* getResult(SyntaxTree* tree) const = 0;

        virtual void output(std::ostream& out) const;
        friend std::ostream& operator<<(std::ostream& os, Expression const& expression);

        virtual void input(std::istream& in);
        friend std::istream& operator>>(std::istream& is, Expression& expression);
    };
}


#endif