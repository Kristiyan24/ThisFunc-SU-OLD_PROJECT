
namespace Solvers
{
	namespace Utils
	{
		template<typename Function>
		inline void skipSymbols(char*& text, Function function)
		{
			while (*text && function(*text)) {
				text++;
			}
		}

		template<typename Function>
		inline void skipSymbols(char*& text, size_t count, Function function)
		{
			if (count >= strlen(text))
				throw std::out_of_range("This text does not have that much characters in it!");

			for (size_t i = 0; i < count; i++)
			{
				if (function(*text))
				{
					continue;
				}
			}
		}

		template<typename Function>
		void readString(char*& text, std::stringstream& stream, Function function)
		{
			while (*text && function(*text))
			{
				stream << *text;
				text++;
			}
		}

		template<typename Function>
		inline void readString(char*& text, std::string& data, Function function)
		{
			std::stringstream stream;
			readString(text, stream, function);
			data = stream.str();
			stream.clear();
		}

		template<typename Function>
		inline void readString(char*& text, std::string& data, size_t count, Function function)
		{
			if (count >= strlen(text))
				throw std::out_of_range("This text does not have that much characters in it!");

			std::stringstream stream;
			for (size_t i = 0; i < count; i++)
			{
				if (function(*text))
					stream << *text;

				text++;
			}

			data = stream.str();
			stream.clear();
		}

		inline void readString(char*& text, std::string& data, size_t count)
		{
			if (count >= strlen(text))
				throw std::out_of_range("This text does not have that much characters in it!");

			std::stringstream stream;
			for (size_t i = 0; i < count; i++)
			{
				stream << *text;
				text++;
			}

			data = stream.str();
			stream.clear();
		}

		inline void Solvers::Utils::skipSpaces(char*& text)
		{
			skipSymbols(text, [](char symbol) -> bool {
				return std::isspace(symbol);
			});
		}

	}
}