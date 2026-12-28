#include <iostream>
#include <unistd.h>
#include <termios.h>

using namespace std;

int main(){
	struct termios old_term;
	struct termios new_term;

	if(tcgetattr(STDIN_FILENO, &old_term) == -1){
		cerr <<"tcgetattr() failed." <<"\n";
		return 1;
	}

	new_term=old_term;

	new_term.c_lflag &= -(ICANON | ECHO);
	new_term.c_cc[VMIN]=1;
	new_term.c_cc[VTIME]=0;

	if(tcsetattr(STDIN_FILENO,TCSANOW ,&new_term) == -1){
                cerr <<"tcsetattr() failed." <<"\n";
                return 1;
        }

	cout<<"press any key (q to quit)"<<flush;
	char ch;
	while(true){
		if(read(STDIN_FILENO, &ch,1) !=1){
			break;
		}
		if(ch=='q'){
			break;
		}
		cout<<"\nYou pressed: "<< ch <<flush;
	}

	if(tcsetattr(STDIN_FILENO,TCSANOW ,&old_term) == -1){
                cerr <<"could not restore terminal settings." <<"\n";
                return 1;
        }
	cout<<"\nTerminal settings restored."<<"\n";
	return 0;
}

