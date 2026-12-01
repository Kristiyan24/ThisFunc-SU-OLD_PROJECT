#include "MapFunction.h"

namespace Functions
{
	std::string MapFunction::getName() const
	{
		return "MapFunction";
	}

	std::string MapFunction::getTrigger() const
	{
		return "map";
	}

	MapFunction* MapFunction::getClone() const
	{
		return new MapFunction(*this);
	}

	Result* MapFunction::getResult(std::vector<Argument*> const& arguments) const
	{
		if (arguments.size() != 2)
		{
			throw FunctionException("MapFunction requires two arguments!!!");
		}

		FunctionData* functionData = dynamic_cast<FunctionData*>(arguments[0]);
		if (!functionData) {
			throw FunctionException("MapFunction can not be calculated because first argument is not function name!!!");
		}

		List* list = dynamic_cast<List*>(arguments[1]);
		if (!list) {
			throw FunctionException("MapFunction can not be calculated because second argument is not function name!!!");
		}
		
		List* newList = new List();
		size_t count = list->getSize();
		for (size_t i = 0; i < count; i++)
		{
			Expression* element = (Expression*)list->getAt(i);
			Expression* result = functionData->getFunction()->getResult({ element });
			newList->addAt(i, result);
		}
		return newList;
	}
}