#ifndef __EXPRESSION_BUILDER_UTILS_H_
#define __EXPRESSION_BUILDER_UTILS_H_

#include <string>
#include <sstream>

namespace Solvers
{
	namespace Utils
	{
		template<typename Function>
		void skipSymbols(char*& text, Function function);

		template<typename Function>
		void skipSymbols(char*& text, size_t count, Function function);

		void readString(char*& text, std::string& data, size_t count);

		template<typename Function>
		void readString(char*& text, std::stringstream& stream, Function function);

		template<typename Function>
		void readString(char*& text, std::string& data, Function function);

		template<typename Function>
		void readString(char*& text, std::string& data, size_t count, Function function);

		void skipSpaces(char*& text);
	};
}

#include "Utils.inl"

#endif