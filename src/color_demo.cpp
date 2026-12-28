#include <iostream>

using namespace std;

int main(){
	const string RESET = "\033[0m";
	const string RED = "\033[31m";
	const string GREEN = "\033[32m";
	const string YELLOW = "\033[33m";
	const string BLUE = "\033[34m";
	const string MAGENTA = "\033[35m";
	const string CYAN = "\033[36m";

	cout<< RED<<"Hperterm text: red"<<RESET<<"\n";
	cout<< GREEN<<"Hperterm text: red"<<RESET<<"\n";
	cout<< YELLOW<<"Hperterm text: red"<<RESET<<"\n";
	cout<< BLUE<<"Hperterm text: red"<<RESET<<"\n";
	cout<< MAGENTA<<"Hperterm text: red"<<RESET<<"\n";
	cout<< CYAN<<"Hperterm text: red"<<RESET<<"\n";
	cout<<"\033[1mHperterm text: red"<<RESET<<"\n";
	cout<<"\033[4mHperterm text: red"<<RESET<<"\n";
	cout<<"Hperterm text: red"<<RESET<<"\n";
	return 0;
}


