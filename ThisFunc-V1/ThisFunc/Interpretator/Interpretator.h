#ifndef __INTERPRETATOR_H_
#define __INTERPRETATOR_H_

#include <iostream>
#include <fstream>
#include <new>

#include "includes.h"

using namespace Core;
using namespace Functions;
using namespace Solvers;
using namespace Exceptions;

class Interpretator
{
public:
    static Interpretator& getInstance();

    static void run();
    static void run(int argc, char** argv);
    static void runLine(std::string const& line, bool print = false);

protected:
    Interpretator() = default;
    Interpretator(Interpretator const& otherInterpretator) = default;
    Interpretator(Interpretator&& otherInterpretator) noexcept = default;
    ~Interpretator() noexcept = default;

    Interpretator& operator=(Interpretator const& otherInterpretator) = default;
    Interpretator& operator=(Interpretator&& otherInterpretator) noexcept = default;

private:
    static void calculate(std::string const& line);
    static void declare(std::string const& line, size_t position);
};

Interpretator& Interpretator::getInstance()
{
    static Interpretator* instance;
    if (!instance)
    {
        instance = new Interpretator();
    }
    return *instance;
}

void Interpretator::run(int argc, char** argv)
{
    std::cout << "ThisFunc Interpretator:" << std::endl;
    if (argc > 2) 
    {
        std::cerr << "Too many arguments for ThisFunc interpretator!!!" << std::endl;
        
    }

    if (argc == 2)
    {
        char const* filePath = argv[1];
        std::ifstream file(filePath);

        if (!file.is_open())
        {
            std::cerr << "The file can not be open!!!" << std::endl;
        }

        if (file.is_open())
        {
            std::string line;
            while (!file.eof())
            {
                std::cout << std::endl;
                std::getline(file, line);
                Interpretator::runLine(line, true);
            }

            std::cout << std::endl;
            std::cout << "File is read!!!" << std::endl;
            file.close();
        }
    }

    Interpretator::run();
}

void Interpretator::run()
{
    while (true)
    {
        std::cout << std::endl;
        std::string line;
        std::getline(std::cin, line);
        runLine(line);
    }
}


void Interpretator::runLine(std::string const& line, bool print)
{
    try
    {
        if (print)
        {
            std::cout << line << std::endl;
        }

        if (line.empty())
        {
            return;
        }

        size_t position = line.find("<-");

        if (position == std::string::npos)
        {
            calculate(line);
        }
        else
        {
            declare(line, position);
        }
    }
    catch (InterpretatorException const& exception)
    {
        std::cout << exception.what() << std::endl;
    }
}

void Interpretator::calculate(std::string const& line)
{
    ExpressionBuilder builder;
    Expression* result = builder.getExpression(line);
    std::cout << "> " << *result->getResult() << std::endl;
    delete result;
}

void Interpretator::declare(std::string const& line, size_t position)
{
    std::string trigger;
    for (size_t i = 0; i < position; i++)
    {
        if (isspace(line[i]))
        {
            continue;
        }
        else if(isalpha(line[i]) || isdigit(line[i]))
        {
            trigger += line[i];
        }
        else
        {
            throw InterpretatorException("Declaration name has bad symbol in it!!!");
        }
    }

    std::string declaration;
    for (size_t i = position + 2; i < line.size(); i++)
    {
        declaration += line[i];
    }

    ExpressionBuilder builder;
    Expression* expression = builder.getExpression(declaration);

    Declaration* result = new Declaration(trigger, expression);
    
    try
    {
        FunctionManager::getInstance().addFunction(result);
        std::cout << "> " << std::endl;
    }
    catch (InterpretatorException const& exception)
    {
        delete result;
        throw exception;
    }
}

#endif