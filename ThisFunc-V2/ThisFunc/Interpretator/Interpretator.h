#ifndef __INTERPRETATOR_H_
#define __INTERPRETATOR_H_

#include <iostream>
#include <fstream>
#include <new>

#include "Includes.h"

using namespace Core;
using namespace Functions;
using namespace Exceptions;
using namespace Solvers;

class Interpretator
{
public:
    static Interpretator& getInstance();

    void run();
    void run(int argc, char** argv);
    void runLine(std::string const& line, bool print = false);

protected:
    Interpretator();
    Interpretator(Interpretator const& otherInterpretator) = default;
    Interpretator(Interpretator&& otherInterpretator) noexcept = default;
    ~Interpretator() noexcept;

    Interpretator& operator=(Interpretator const& otherInterpretator) = default;
    Interpretator& operator=(Interpretator&& otherInterpretator) noexcept = default;

private:
    void calculate(std::string const& line);
    void declare(std::string const& line);

private:
    FunctionManager* functionManager;
};


#endif