#include <iostream>
#include <unistd.h>

using namespace std;

int main(){
	const char message[]="Hello from stdout using write()!\n";
	const char error[]="hello from stderr using write()!\n";

	write(STDOUT_FILENO, message,sizeof(message)-1);
	write(STDERR_FILENO, error,sizeof(error)-1);
	return 0;
}

