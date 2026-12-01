#include "FunctionManager.h"

namespace Solvers
{
	FunctionManager::FunctionManager()
	{

	}

	FunctionManager::FunctionManager(FunctionManager const& otherManager)
	{
		Copy(otherManager);
	}

	FunctionManager::FunctionManager(FunctionManager&& otherManager) noexcept
	{
		Move(std::move(otherManager));
	}

	FunctionManager::~FunctionManager() noexcept
	{
		Free();
	}

	FunctionManager& FunctionManager::operator=(FunctionManager const& otherManager)
	{
		if (this != &otherManager)
		{
			Free();
			Copy(otherManager);
		}

		return *this;
	}

	FunctionManager& FunctionManager::operator=(FunctionManager&& otherManager) noexcept
	{
		if (this != &otherManager)
		{
			Free();
			Move(std::move(otherManager));
		}

		return *this;
	}

	Function* FunctionManager::get(std::string const& name) const
	{
		for (Data const& data : map)
		{
			if (data.name == name) {
				return data.function;
			}
		}

		throw SolverException("Function Manager does not have function with that name!!!");
	}

	bool FunctionManager::has(std::string const& name) const
	{
		for (Data const& data : map)
		{
			if (data.name == name) {
				return true;
			}
		}

		return false;
	}

	void FunctionManager::add(std::string const& name, Function* function)
	{
		if (!function)
			throw SolverException("Function Manager can not have initialized function!!!");

		if (name.empty())
			throw SolverException("Function Manager can not have function with empty name!!!");

		if (has(name))
			throw SolverException("Function Manager can not have multiple functions with same name!!!");

		Data data;
		data.name = name;
		data.function = function;

		map.push_back(data);
	}

	void FunctionManager::add(std::string const& name, Declaration* function)
	{
		add(name, (Function*)function);
	}

	Function* FunctionManager::remove(std::string const& name)
	{
		size_t size = count();
		for (size_t i = 0; i < size; i++)
		{
			Data& data = map[i];
			if (data.name == name)
			{
				data.name.clear();
				delete data.function;
				map.erase(map.begin() + i);
			}
		}

		throw SolverException("Function Manager does not have function with that name!!!");
	}

	size_t FunctionManager::count() const
	{
		return map.size();
	}

	void FunctionManager::Copy(FunctionManager const& otherManager)
	{
		for (Data const& data : otherManager.map)
		{
			Data newData;
			newData.name = data.name;
			newData.function = (Function*)data.function->getClone();
			map.push_back(newData);
		}
	}

	void FunctionManager::Move(FunctionManager&& otherManager) noexcept
	{
		map = std::move(otherManager.map);
	}

	void FunctionManager::Free() noexcept
	{
		for (Data& data : map)
		{
			data.name.clear();
			delete data.function;
		}
	}
}