#include <iostream>
#include <unistd.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <termios.h>

using namespace std;

volatile sig_atomic_t resized = 0;

void handle_resize(int){
	resized =1;
}

void show_terminal_size(){
	struct winsize size{};

	if (ioctl(STDIN_FILENO, TIOCGWINSZ,&size) == -1)
	{
		cerr<< "Could not get terminal size." << "\n";
		return;
	}
	cout << "Terminal dimensions: "
		<<size.ws_col << "columns x"
		<<size.ws_row << "rows"
		<<"\n";
}
int main(){
	if(!isatty(STDIN_FILENO))
	{
		cerr<<"please run this program in terminal."<<"\n";
	        return 1;
	}
	struct sigaction action{};

	action.sa_handler = handle_resize;
	sigemptyset(&action.sa_mask);
	action.sa_flags=0;

	if(sigaction(SIGWINCH, &action,nullptr)==-1){
		cerr << "sigation failed."<<"\n";
		return 1;
	}
	cout<< "Hyper term resize detector started" <<"\n";

	show_terminal_size();

	cout<<"Resize your terminal window to test it."<<"\n";
	cout<<"Press Ctrl+c to exit"<<"\n";

	while(true){
		pause();
		if(resized){
			resized=0;
			cout<<"\nTerminal resized"<<"\n";
			show_terminal_size();
		}
	}
	return 0;
}

