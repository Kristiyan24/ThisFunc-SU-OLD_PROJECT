#ifndef __FunctionManager_H_
#define __FunctionManager_H_

#include <iostream>
#include <new>
#include <map>

#include "../../Core/Core.h"
#include "../../Functions/Functions.h"
#include "../../Exceptions/Exceptions.h"

namespace Solvers
{
	using namespace Core;
	using namespace Functions;
	using namespace Exceptions;

	class FunctionManager
	{
	public:
		FunctionManager();
		FunctionManager(FunctionManager const& otherManager);
		FunctionManager(FunctionManager&& otherManager) noexcept;
		~FunctionManager() noexcept;

		FunctionManager& operator=(FunctionManager const& otherManager);
		FunctionManager& operator=(FunctionManager&& otherManager) noexcept;

		Function* get(std::string const& name) const;
		bool has(std::string const& name) const;
		void add(std::string const& name, Function* function);
		void add(std::string const& name, Declaration* function);
		Function* remove(std::string const& name);
		size_t count() const;

	protected:
		void Copy(FunctionManager const& otherManager);
		void Move(FunctionManager&& otherManager) noexcept;
		void Free() noexcept;

	private:
		struct Data
		{
			std::string name;
			Function* function;
		};

		std::vector<Data> map;
	};
}



#endif