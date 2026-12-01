#ifndef __SOLVER_EXCEPTION_H_
#define __SOLVER_EXCEPTION_H_

#include "InterpretatorException.h"

namespace Exceptions
{
    class SolverException : public InterpretatorException
    {
    public:
        SolverException(const char* message) : InterpretatorException(message) {}
    };
}

#endif