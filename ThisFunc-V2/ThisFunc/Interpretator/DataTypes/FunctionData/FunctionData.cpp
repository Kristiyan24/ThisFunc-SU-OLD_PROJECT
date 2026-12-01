#include "FunctionData.h"

namespace DataTypes
{
	FunctionData::FunctionData(Function* function) : function(function)
	{
		if (!function)
		{
			throw DataException("FunctionData must be initialized!!!");
		}
	}

	FunctionData::FunctionData(FunctionData const& otherData)
	{
		function = otherData.function->getClone();
	}

	FunctionData::FunctionData(FunctionData&& otherData) noexcept
	{
		function = otherData.function;
		otherData.function = nullptr;
	}

	FunctionData::~FunctionData() noexcept
	{
		delete function;
	}

	FunctionData& FunctionData::operator=(FunctionData const& otherData)
	{
		if (this != &otherData)
		{
			delete function;
			function = otherData.function->getClone();
		}
		return *this;
	}

	FunctionData& FunctionData::operator=(FunctionData&& otherData) noexcept
	{
		if (this != &otherData)
		{
			delete function;
			function = otherData.function;
			otherData.function = nullptr;
		}
		return *this;
	}
	
	FunctionData* FunctionData::getClone() const
	{
		return new FunctionData(*this);
	}
	
	std::string FunctionData::dataType() const
	{
		return "FunctionData";
	}
	
	void FunctionData::output(std::ostream& out) const
	{
		out << *function;
	}
	
	Function const* FunctionData::getFunction() const
	{
		return function;
	}
	
	void FunctionData::setFunction(Function* otherFunction)
	{
		if (!otherFunction)
		{
			throw DataException("FunctionData must be initialized!!!");
		}
		delete function;
		function = otherFunction;
	}
}
