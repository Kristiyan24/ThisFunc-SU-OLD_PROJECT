#include "Debuger.h"
inline Debuger& Debuger::getInstance()
{
    static Debuger instance;
    return instance;
}

inline bool Debuger::isEnabled() const
{
    return enabled;
}

inline void Debuger::setEnabled(bool enable)
{
    enabled = enable;
}

inline size_t Debuger::getSpaces() const
{
    return size_t();
}

inline void Debuger::setSpaces(size_t count)
{
    spaces = count;
}

inline void Debuger::increaseSpaces(size_t count)
{
    spaces += count;
}

inline void Debuger::decreaseSpaces(size_t count)
{
    spaces -= count;
}

template <typename T>
inline Debuger& Debuger::operator<<(T const& value)
{
    if (enabled) {
        if (startLine) {
            std::cout << std::string(spaces, ' ');
            startLine = false;
        }
        std::cout << value;
    }
    return *this;
}

inline Debuger& Debuger::operator<<(std::ostream& (*manip)(std::ostream&))
{
    if (enabled) {
        if (manip == static_cast<std::ostream & (*)(std::ostream&)>(std::endl)) {
            startLine = true;
        }

        std::cout << manip;
    }
    return *this;
}
