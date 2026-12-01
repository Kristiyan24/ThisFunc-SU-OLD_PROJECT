#ifndef __INTERPRETATOR_CORE_EXCEPTION_H_
#define __INTERPRETATOR_CORE_EXCEPTION_H_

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