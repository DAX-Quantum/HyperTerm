#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
using namespace std;

int main(){
	cout<<"pARENT:lAUNCHING a program."<<"\n";
	pid_t pid=fork();
	if(pid<0){
		cerr<<"fork failed"<<"\n";
		return 1;
	}
	if(pid==0){
		cout<<"child: starting echo"<<"\n";
		execl("/bin/echo","echo","hello from dax",nullptr);
		cerr<<"execl failed"<<"\n";
		return 1;
	}
	int status;
	waitpid(pid,&status,0);

	if(WIFEXITED(status)){
		cout<<"parent: child exit status = "<<WEXITSTATUS(status)<<"\n";
	}
	cout<<"pARENT: launcher finished"<<"\n";
	return 0;
}

