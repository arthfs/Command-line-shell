#ifndef LIB_H
#define LIB_H 
#include<stdio.h>
#include<stdlib.h>

#include<ctype.h>

#define BUFFSIZE 256

extern int INITIAL;
extern int last_command_status;

typedef struct 
{
    int fd;
    int pos;
    char operator;
    char* filename;
} redirection;

typedef struct ops 
{

int pos;
int value;

} operators;

typedef struct st_command 
{
    char** argv;
    int argc;
    int maxargv;

    int* pipe_positions;  
    int pipe_count;
    int max_pipes;

    redirection** redirs;
    int capacity;
    int redir_count;

    int status;

   
} command;

extern command** commands;
extern int current_cmd;
extern operators* opr;
extern int max_operators;
extern int operator_count;

void test_arguments(int, char**);
command* get_cmd();
redirection* get_redir(char** ,char*, int , int );
void read_file(char*);
int search (operators* , int);
void cleanup();
void welcome();
#endif