#include "Expression.h"

namespace Core
{
	void Expression::output(std::ostream& out) const
	{

	}

	void Expression::input(std::istream& in)
	{

	}
	
	std::ostream& operator<<(std::ostream& os, Expression const& expression)
	{
		expression.output(os);
		return os;
	}
	
	std::istream& operator>>(std::istream& is, Expression& expression)
	{
		expression.input(is);
		return is;
	}
}


