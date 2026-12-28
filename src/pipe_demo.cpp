#include <iostream>
#include <unistd.h>
#include <cstring>

using namespace std;

int main(){
	int fd[2];
	if(pipe(fd)==-1){
		cerr<<"pipe failed"<<"\n";
		return 1;
	}

	const char m[]="Hello through a pipe!";

	ssize_t written = write(fd[1], m, strlen(m));

	if(written == -1){
		cerr << "write() failed."<<"\n";
		close(fd[0]);
		close(fd[1]);
		return 1;
	}
	char buffer[100];
	ssize_t bytes_read=read(fd[0],buffer,sizeof(buffer));

	if(bytes_read==-1){
		cerr << "read() failed."<<"\n";
		close(fd[0]);
		close(fd[1]);
		return 1;
	}

	cout<<"Received: ";
	cout.write(buffer,bytes_read);
	cout<<"\n";

	close(fd[0]);
	close(fd[1]);

	return 0;
}

