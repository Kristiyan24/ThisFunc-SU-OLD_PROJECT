#include "Interpretator.h"

inline Interpretator::Interpretator()
{
    functionManager = new FunctionManager();
    functionManager->add("add", new AddFunction());
    functionManager->add("sub", new SubFunction());
    functionManager->add("mul", new MulFunction());
    functionManager->add("div", new DivFunction());
    functionManager->add("pow", new PowFunction());
    functionManager->add("sqrt", new SqrtFunction());
    functionManager->add("sin", new SinFunction());
    functionManager->add("cos", new CosFunction());
    functionManager->add("eq", new EqFunction());
    functionManager->add("nand", new NandFunction());
    functionManager->add("le", new LeFunction());
    functionManager->add("if", new IfFunction());
    functionManager->add("list", new ListFunction());
    functionManager->add("head", new HeadFunction());
    functionManager->add("tail", new TailFunction());
    functionManager->add("filter", new FilterFunction());
    functionManager->add("map", new MapFunction());
}

Interpretator::~Interpretator() noexcept
{
    delete functionManager;
}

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
        std::cout << "Too many arguments for ThisFunc interpretator!!!" << std::endl;
    }
    else if (argc == 2)
    {
        char const* filePath = argv[1];
        std::ifstream file(filePath);

        if (!file.is_open())
        {
            std::cout << "The file can not be open!!!" << std::endl;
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
        if (line == "exit") {
            return;
        }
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
            declare(line);
        }
    }
    catch (InterpretatorException const& exception)
    {
        std::cout << exception.what() << std::endl;
    }
}

void Interpretator::calculate(std::string const& line)
{
    try
    {
        ExpressionBuilder builder(functionManager);
        SyntaxTree* tree = builder.build(line);
        ExpressionSolver solver(tree);
        Expression* result = solver.getResult();
        std::cout << "> " << *result << std::endl;
        delete result;
        delete tree;
    }
    catch (InterpretatorException const& exception)
    {
        std::cout << "> " << exception.what() << std::endl;
    }
    catch (std::exception const& exception)
    {
        std::cout << "> " << "Unknown exception" << std::endl;
    }
}

void Interpretator::declare(std::string const& line)
{
    try
    {
        DeclarationBuilder builder(functionManager);
        builder.declare(line);
        std::cout << "> " << std::endl;
    }
    catch (InterpretatorException const& exception)
    {
        std::cout << "> " << exception.what() << std::endl;
    }
    catch (std::exception const& exception)
    {
        std::cout << "> " << "Unknown exception" << std::endl;
    }
}
