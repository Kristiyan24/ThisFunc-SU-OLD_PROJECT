#ifndef __DEBUG_H_
#define __DEBUG_H_

#include <iostream>
#include <string>

class Debuger
{
public:
    static Debuger& getInstance();

    bool isEnabled() const;
    void setEnabled(bool enable);

    size_t getSpaces() const;
    void setSpaces(size_t spaces);
    void increaseSpaces(size_t count);
    void decreaseSpaces(size_t count);

    template <typename T>
    Debuger& operator<<(T const& value);

    Debuger& operator<<(std::ostream& (*manip)(std::ostream&));

protected:
    Debuger() = default;
    Debuger(Debuger const& otherDebuger) = delete;
    Debuger(Debuger&& otherDebuger) = delete;
    Debuger& operator=(Debuger const& otherDebuger) = delete;
    Debuger& operator=(Debuger&& otherDebuger) = delete;

private:
    size_t spaces = 0;
    bool enabled = true;
    bool startLine = true;
};


#include "Debuger.inl"

#endif