#include "Variable.h"
#include "../../Exceptions/Exceptions.h"
#include "../../Solvers/Structures/Structures.h"

namespace Core
{
    Variable::Variable(size_t number) : Variable(number, nullptr)
    {

    }

    Variable::Variable(size_t number, Expression* expression) : number(number), expression(expression)
    {

    }

    Variable* Core::Variable::getClone() const
    {
        return new Variable(number, expression);
    }

    Variable::operator size_t() const
    {
        return number;
    }

    void Variable::setExpression(Expression* otherExpression)
    {
        expression = otherExpression;
    }

    Expression const* Variable::getExpression() const
    {
        return expression;
    }

    std::string Variable::exprType() const
    {
        return "Variable";
    }

    Expression* Variable::getResult(SyntaxTree* tree) const
    {
        return expression->getClone();
    }

    void Variable::output(std::ostream& out) const
    {
        if (expression) {
            out << *expression;
            return;
        }
        out << "#" << number;
    }

    bool operator==(Variable const& lhs, Variable const& rhs)
    {
        return lhs.number == rhs.number;
    }

    bool operator!=(Variable const& lhs, Variable const& rhs)
    {
        return lhs.number != rhs.number;
    }

    bool operator< (Variable const& lhs, Variable const& rhs)
    {
        return lhs.number < rhs.number;
    }

    bool operator> (Variable const& lhs, Variable const& rhs)
    {
        return lhs.number > rhs.number;
    }

    bool operator<=(Variable const& lhs, Variable const& rhs)
    {
        return lhs.number <= rhs.number;
    }

    bool operator>=(Variable const& lhs, Variable const& rhs)
    {
        return lhs.number >= rhs.number;
    }

}