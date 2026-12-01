#ifndef __FUNCTION_EXCEPTION_H_
#define __FUNCTION_EXCEPTION_H_

#include "InterpretatorException.h"

namespace Exceptions
{
    class FunctionException : public InterpretatorException
    {
    public:
        FunctionException(const char* message) : InterpretatorException(message) {}
    };
}

#endif