#ifndef __INTERPRETATOR_NOT_IMPLEMENT_EXCEPTION_H_
#define __INTERPRETATOR_NOT_IMPLEMENT_EXCEPTION_H_

#include "InterpretatorException.h"

namespace Exceptions
{
    class NotImplementException : public InterpretatorException
    {
    public:
        NotImplementException() : InterpretatorException("Not Implemented!!!") {}
        NotImplementException(const char* message) : InterpretatorException(message) {}
    };
}

#endif