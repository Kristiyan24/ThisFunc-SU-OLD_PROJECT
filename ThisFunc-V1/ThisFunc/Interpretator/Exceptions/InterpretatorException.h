#ifndef __INTERPRETATOR_EXCEPTION_H_
#define __INTERPRETATOR_EXCEPTION_H_

#include <string>
#include <exception>

namespace Exceptions
{
    class InterpretatorException : public std::exception
    {
    public:
        InterpretatorException(const char* message) : message(message) { }
        virtual ~InterpretatorException() { this->message.clear(); }
        const char* what() const throw() { return message.c_str(); }

    private:
        std::string message;
    };
}

#endif