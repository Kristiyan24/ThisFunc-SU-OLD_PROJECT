#ifndef __CORE_EXCEPTION_H_
#define __CORE_EXCEPTION_H_

#include "InterpretatorException.h"

namespace Exceptions
{
    class CoreException : public InterpretatorException
    {
    public:
        CoreException(const char* message) : InterpretatorException(message) {}
    };
}

#endif