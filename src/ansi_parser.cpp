#include <iostream>
#include <string>

using namespace std;

enum class ParserState
{
	NORMAL,
	ESCAPE,
	CSI
};

class ANSIParser
{
private:
	ParserState state = ParserState::NORMAL;
	string parameters;
public:
	void process(char ch)
	{
		switch (state)
		{
			case ParserState::NORMAL:
				if (ch== '\033'){
					state = ParserState::ESCAPE;
				}
				else
				{
					cout <<ch;
				}

				break;
			case ParserState::ESCAPE:
				if (ch=='[')
				{
					parameters.clear();
					state=ParserState::CSI;
				}
				else{
					state = ParserState::NORMAL;
				}
				break;

			case ParserState::CSI:
				if(ch>='0' && ch <= '9')
				{
					parameters+=ch;
				}
				else if(ch==';')
				{
					parameters+=ch;
				}
				else
				{
					execute(ch);
					state=ParserState::NORMAL;
				}
				break;
		}
	}
	void execute(char command)
	{
		if(command == 'm'){
			if(parameters == "31")
			{
				cout<<"\033[31m";
			}
			else if(parameters == "32")
			{
				cout <<"\033[32m";
			}
			else if(parameters == "0" || parameters.empty())
			{
				cout<<"\033[0m";
			}
		}
	}
};

int main()
{
	ANSIParser parser;
	string input=
		"Hello"
		"\033[31m"
		"Red World"
		"\033[0m"
		" Normal Again\n";

	for (char ch : input)
	{
		parser.process(ch);
	}
	return 0;
}

