#include <iostream>
#include <cstdlib>

using namespace std;

int main(){
	const char* home=getenv("HOME");
	const char* path=getenv("PATH");
	if(home!=nullptr){
		cout<<"Home directory"<< home <<"\n";
	}
	else{
		cout<<"home is not set"<<"\n";
	}

	if(path!=nullptr){
		cout<<"PATH: " <<path<<"\n";
	}
	else{
		cout<<"PATH is not set"<<"\n";
	}
	return 0;
}

