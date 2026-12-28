#include <iostream>
#include <csignal>
#include <unistd.h>

using namespace std;

volatile sig_atomic_t interrupted = 0;

void handle_signal(int){
	interrupted=1;
}
int main(){
	struct sigaction action{};

	action.sa_handler = handle_signal;

	sigemptyset(&action.sa_mask);

	action.sa_flags=0;

	if(sigaction(SIGINT, &action,nullptr)==-1){
		cerr <<"sigaction failed"<<"\n";
		return 1;
	}
	cout<<"Hyperterm signal demo is running"<<"\n";
	cout<<"Pree Ctrl+c to interrupt it"<<"\n";

	while(!interrupted){
		pause();
	}

	cout<<"\nSIGINT recieved"<<"\n";
	cout<<"Program is exiting safely."<<"\n";

	return 0;

}


