#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include<signal.h>
#include "lib.h"
#include "lib2.h"
#include<unistd.h>


volatile sig_atomic_t g_got_signal = 0;

void handle_signal(int sig) 
{
    if (sig == SIGINT) 
    {
        write(STDOUT_FILENO, "\nmysh> ", 7);
        g_got_signal = 0;
    }
}

void setup_signal_handlers(void) {
    
    signal(SIGTSTP, SIG_IGN);  
    signal(SIGINT,SIG_IGN);
}


int main(int argc ,char** argv)
{   setup_signal_handlers();
    
    if (argc == 2)
    {   
        test_arguments(argc,argv);
        read_file(argv[1]);
        
    }

    else if (argc == 1)
    {   welcome();
        read_file(NULL);
    }


    cleanup();
    return EXIT_SUCCESS;
}