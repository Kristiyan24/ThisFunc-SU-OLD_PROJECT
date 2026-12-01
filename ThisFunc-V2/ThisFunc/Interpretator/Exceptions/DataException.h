#ifndef __DATA_EXCEPTION_H_
#define __DATA_EXCEPTION_H_

#include "InterpretatorException.h"

namespace Exceptions
{
    class DataException : public InterpretatorException
    {
    public:
        DataException(const char* message) : InterpretatorException(message) {}
    };
}

#endif