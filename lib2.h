#include "lib.h"

char* which(char* ) ;
void execute_simple(command*);

void execute_pipe(command*);
void execute(command* );
void execute_redirection(command*);
void decide_exec(int h);
redirection** get_redirection(command* );
int is_builtin(const char* ) ;
void clean_redir(redirection** ,int );
char* pwd();
int cd (char* destination);
void die(char** arr);
void exitt();