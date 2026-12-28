#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

using namespace std;

int main(){
	cout<<"Hyperterm: starting"<<"\n";

	pid_t pid =fork();

	if(pid<0){
		cerr<<"fork failed"<<"\n";
		return 1;
	}
	if(pid==0){
		execlp("ls","ls","-l",nullptr);
		cerr<<"could not execute ls"<<"\n";
		return 1;
	}
	int status;
	if(waitpid(pid,&status,0)==-1){
		cerr<<"waitpid failed"<<"\n";
		return 1;
	}
	if(WIFEXITED(status)){
		cout<<"Hyperterm: ls exit code = "<<WEXITSTATUS(status)<<"\n";
	}
	return 0;
}

