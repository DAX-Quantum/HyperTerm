#include <iostream>
#include <unistd.h>

using namespace std;
int main(){
	cout<<"\033[2J";
	cout<<"\033[H";
	cout<<"\033[6;10H";

	cout<<"\033[32M";
	cout<<"Helooooooooooo";
	cout<<"\033[0m";
	cout<<"\033[9;5H";

	cout<<"screen control is working";
	cout.flush();

	sleep(3);
	cout<<"\033[2J\033[H";
	cout<<"Hyperterm screen demo finished"<<"\n";
	return 0;
}


