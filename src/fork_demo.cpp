#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

using namespace std;
int main(){
	cout<< "Before fork(). PID: "<<getpid()<<"\n";
	pid_t pid=fork();
	if(pid<0){
		cerr<<"fork() failed.\n";
		return 1;
	}
	else if(pid==0){
		cout<<"I am child process.\n";
		cout<<"My PID: " <<getpid() <<"\n";
		cout<<"My Parent's PID: "<<getpid()<<"\n";
	}
	else{
		cout<<"I am the parent process.\n";
		cout<< "My PID: "<<getpid()<<"\n";
		cout<<"My child's PID: "<<pid<<"\n";

		waitpid(pid,nullptr,0);
	}
	return 0;
}

