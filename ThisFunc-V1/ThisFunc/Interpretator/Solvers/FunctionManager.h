#ifndef __FunctionManager_H_
#define __FunctionManager_H_

#include <iostream>
#include <new>
#include <vector>

#include "../Exceptions/Exceptions.h"
#include "../Core/Core.h"
#include "../Functions/Functions.h"

namespace Solvers
{
    using namespace Core;
    using namespace Functions;
    using namespace Exceptions;

    class FunctionManager
    {
    public:
        static FunctionManager& getInstance();

        size_t functionsCount() const;
        bool hasFunction(std::string const& trigger) const;
        Function const* getFunction(std::string const& trigger) const;
        void addFunction(Function* function);
        void removeFunction(std::string const& trigger);

    protected:
        FunctionManager();
        FunctionManager(FunctionManager const& otherFunctionManager) = default;
        FunctionManager(FunctionManager&& otherFunctionManager) noexcept = default;
        ~FunctionManager() noexcept;

        FunctionManager& operator=(FunctionManager const& otherFunctionManager) = default;
        FunctionManager& operator=(FunctionManager&& otherFunctionManager) noexcept = default;

    private:
        std::vector<Function*> functions;
    };


    FunctionManager::FunctionManager()
    {
		this->addFunction(new AddFunction());
		this->addFunction(new SubFunction());
		this->addFunction(new MulFunction());
		this->addFunction(new DivFunction());
		this->addFunction(new PowFunction());
		this->addFunction(new SqrtFunction());
		this->addFunction(new SinFunction());
		this->addFunction(new CosFunction());
		this->addFunction(new EqFunction());
		this->addFunction(new NandFunction());
		this->addFunction(new LeFunction());
		this->addFunction(new IfFunction());
		this->addFunction(new ListFunction());
		this->addFunction(new HeadFunction());
		this->addFunction(new TailFunction());
		this->addFunction(new FilterFunction());
		this->addFunction(new MapFunction());


		this->addFunction(new ClearScreen());
    }

	FunctionManager::~FunctionManager() noexcept
    {
        size_t functionsCount = this->functionsCount();
        for (size_t i = 0; i < functionsCount; i++)
        {
            delete this->functions[i];
        }
    }

	FunctionManager& FunctionManager::getInstance()
	{
		static FunctionManager* instance;
		if (!instance)
		{
			instance = new FunctionManager();
		}

		return *instance;
	}

	size_t FunctionManager::functionsCount() const
	{
		return this->functions.size();
	}

	bool FunctionManager::hasFunction(std::string const& trigger) const
	{
		return getFunction(trigger) != nullptr;
	}

	Function const* FunctionManager::getFunction(std::string const& trigger) const
	{
		size_t count = functionsCount();
		for (size_t i = 0; i < count; i++)
		{
			if (this->functions[i]->trigger() == trigger)
			{
				return this->functions[i];
			}
		}
		return nullptr;
	}

	void FunctionManager::addFunction(Function* function)
	{
		if (!function)
		{
			throw InterpretatorException("Can not register nullptr fuction!!!");
		}

		if (this->hasFunction(function->trigger()))
		{
			throw InterpretatorException("Can not register multiple functions with same name!!!");
		}

		this->functions.push_back(function);
	}

	void FunctionManager::removeFunction(std::string const& trigger)
	{
		size_t count = functionsCount();
		for (size_t i = 0; i < count; i++)
		{
			Function* function = this->functions[i];
			if (function->trigger() == trigger)
			{
				this->functions.erase(this->functions.begin() + i);
				delete function;
			}
		}

		throw InterpretatorException("Can not unregister function that is not registered!!!");
	}
}

#endif