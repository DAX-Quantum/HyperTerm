#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>



using namespace std;
int main(){
	cout<<"Parent creating a child process"<<"\n";

	pid_t pid = fork();
	if(pid<0){
		cerr<<"fork failed"<<"\n";
		return 1;
	}
	else if(pid==0){
		cout<<"child: starting work"<<"\n";
		sleep(3);
		cout<<"child: ork finished"<<"\n";
		return 7;
	}
	cout<<"parent: waiting for child"<<pid<<"\n";

	int status;
	pid_t result=waitpid(pid,&status,0);
	if(result==-1){
		cerr<<"waitpid failed"<<"\n";
		return 1;
	}
	if(WIFEXITED(status)){
		cout<<"Parent : child exited with status"<<WEXITSTATUS(status)<<"\n";
	}
	cout<<"Parent : finished"<<"\n";

	return 0;
}

