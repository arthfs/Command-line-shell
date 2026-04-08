#include<stdio.h>
#include<assert.h>
#include<stdlib.h>
#include "lib.h"
extern command** commands;
extern int num_commands;
extern int current_cmd;



void valid()
{
    char* path = "test_valid_basic.txt";
    read_file(path);
    int succeded = 0;
    for (int h=0;h<current_cmd;h++)
    {
       
        if (commands[h]->status == 0) succeded+=1;
    }

    assert(succeded == current_cmd);
    cleanup();
    commands = NULL;
    current_cmd = 0;
}

void invalid()
{
    char* path = "test_invalid_basic.txt";
    read_file(path);
    int failed = 0;
    for (int h = 0; h<current_cmd;h++)
    {
       // printf("%d %s\n",commands[h]->status,commands[h]->argv[0]);
        if (commands[h]->status != 0) failed+=1;
    }

    assert(failed == current_cmd);
    //cleanup();
}

int main ()
{
    valid();
    invalid();
    return EXIT_SUCCESS;
}