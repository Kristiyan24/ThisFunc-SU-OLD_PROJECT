#include "Data.h"
#include "../../Solvers/Structures/Structures.h"

namespace Core
{
    std::string Data::exprType() const
    {
        return "Data - " + dataType();
    }

    Expression* Data::getResult(SyntaxTree* tree) const
    {
        return getClone();
    }
}