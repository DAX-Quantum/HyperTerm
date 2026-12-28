#include <iostream>
#include <unistd.h>
#include <fcntl.h>

using namespace std;

int main(){
	int fd=open("redirected.txt",O_WRONLY | O_CREAT | O_TRUNC, 0644);

	if(fd==-1){
		cerr<<"open() failed"<<endl;
		return 1;
	}

	if(dup2(fd,STDOUT_FILENO)==-1){
		cerr<< "dup2() failed."<<"\n";
		close(fd);
		return 1;
	}
	close(fd);
	cout<<"This message goes into redirected.txt"<<"\n";
	return 0;
}

