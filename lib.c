#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <ctype.h>
#include <limits.h>
#include <sys/wait.h>
#include "lib.h"
#include "lib2.h"

#ifndef _POSIX_C_SOURCE
// Custom strdup implementation for C99
char* strdup(const char* s) 
{
    if (s == NULL) return NULL;
    size_t len = strlen(s) + 1;
    char* copy = malloc(len);
    if (copy != NULL) {
        memcpy(copy, s, len);
    }
    return copy;
}
#endif


int INITIAL = 100;
command** commands = NULL;
int current_cmd = 0;  
int max_operators = 4;
int operator_count = 0;
operators* opr = NULL;



void welcome()
{  
    printf("Welcome to my shell!\n");
}

int comp(const void *a, const void *b) 
{
    const operators *o1 = (const operators*)a;
    const operators *o2 = (const operators*)b;
    return o1->pos - o2->pos;
}

void sort(operators* arr,int n) 
{
    qsort(arr,n,sizeof(operators),comp);
}

int search(operators* arr,int target)
{
    qsort(opr,operator_count,sizeof(operators),comp);
    int i = 0, j = operator_count-1;
    while (i<=j)
    {   
        int m  = i+((j-i)/2);
        if (opr[m].pos == target) return m;
        else if (opr[m].pos<target) i = m+1; 
        else if (opr[m].pos>target) j = m-1;
    }
    return -1;
    
}

command* get_cmd() 
{
    command* mycommand = malloc(sizeof(command));
    if (!mycommand) return NULL;
    
    mycommand->maxargv = 16;
    mycommand->argc = 0;
    mycommand->argv = calloc(mycommand->maxargv + 1, sizeof(char*));
    if (!mycommand->argv) {
        free(mycommand);
        return NULL;
    }

    mycommand->max_pipes = 8;
    mycommand->pipe_count = 0;
    mycommand->pipe_positions = calloc(mycommand->max_pipes, sizeof(int));
    
    mycommand->capacity = 4;
    mycommand->redirs = calloc(mycommand->capacity,sizeof(redirection*));
    mycommand->redir_count = 0;

    mycommand->status = 0;

   
    
    return mycommand;
}

char* to_lower( char* word)
{
    char* temp = malloc(strlen(word)+1);
    if (temp == NULL) return NULL;
    for (int h = 0;word[h];h++)
    {
        temp[h] = tolower(word[h]);
    }
    temp[strlen(word)] = '\0';
    return temp;
}


void test_arguments(int n, char** args) 
{
    if (n > 2) 
    {
        fprintf(stderr, "the program takes at most one argument\n");
    }
}

int is_digit(char* target)
{
    for (int e=0;target[e];e++)
    {
        if (!isdigit(target[e])) return -1;
    }
    return 0;
}


redirection* get_redir(char** argv,char* right_token,int p, int n)
{
    //printf("right token %s \n",right_token);
    if (p == n-1) 
       {
        return NULL;
       }

       redirection* redir = malloc(sizeof(redirection));
       if (redir == NULL)
       {
        perror("failed allocation");
        return NULL;
       }

       
        //printf("%d ",cmd->redirs[h] );
        int left = p - 1 , right = p+1;
       // printf("!!%d %d %d\n",left,right,n);
        if (left<0) left = 0;
       
        if (left !=0  && is_digit(argv[left]) == 0)
            {   
                int i = atoi( argv[left]); 
                
                redir->fd = i;
                if (right<n)
                {
                    redir->filename = malloc(strlen(right_token)+1* sizeof(char));
                    if (redir->filename == NULL)
                    {
                        perror("failed allocation");
                        return NULL;
                    }
                   strcpy(redir->filename , right_token);
                }
                else 
                {   
                    redir->filename = NULL; 
                }      

            }
            
            else if (left == 0 || ( is_digit (argv [left]) == -1 ) )
            {
                
                int j = strcmp(argv[p],">") == 0 ? 1: 0;
          
                
                redir->fd = j;
                //printf("$$%s",argv[right]);
                
                if (right < n)
                {
                    redir->filename = malloc(strlen(right_token)* sizeof(char));
                    if (redir->filename == NULL)
                    {
                        perror("failed allocation");
                        return NULL;
                    }
                    strcpy ( redir->filename , right_token);
                }
                else redir->filename = NULL; 
                
            }
            
    return redir;      
 
}

char* which(char* target) 
{
   
    if (strcmp(target, "cd") == 0 || strcmp(target, "pwd") == 0 || 
        strcmp(target, "which") == 0 || strcmp(target, "exit") == 0 || 
        strcmp(target, "die") == 0) {
        return NULL;  
    }
    
   
    if (strchr(target, '/') != NULL) 
    {
     
        if (access(target, X_OK) == 0) 
        {
            return strdup(target);
        }
        return NULL;
    }
   
    const char* search_paths[] = {"/usr/local/bin", "/usr/bin", "/bin"};
    
    for (int i = 0; i < 3; i++) 
    {
        char full_path[256];
        snprintf(full_path, sizeof(full_path), "%s/%s", search_paths[i], target);
        
        if (access(full_path, X_OK) == 0) 
        {
            return strdup(full_path);
        }
    }
    
    return NULL;  
}

void read_file(char* path) 
{   
    int mode = isatty(STDIN_FILENO);
    commands = calloc(INITIAL, sizeof(command*));
    opr = calloc(max_operators, sizeof(operators));
    if (!commands) 
    {
        perror("Failed to allocate commands array");
        return;
    }

    commands[0] = get_cmd();
    if (!commands[0]) 
    {
        perror("Failed to create first command");
        free(commands);
        return;
    }

    if (path != NULL) 
    {
        struct stat file;
        if (stat(path, &file) == -1) 
        {
            perror("stat");
            exit(EXIT_FAILURE);
        }

        if (!S_ISREG(file.st_mode)) 
        {
            fprintf(stderr, "path is not a file\n");
            exit(EXIT_FAILURE);
        }

        if (access(path, R_OK) == -1) 
        {
            fprintf(stderr, "No read permission\n");
            exit(EXIT_FAILURE);
        }
    }

    char buff[BUFFSIZE + 1];
    int fd = (path == NULL) ? STDIN_FILENO : open(path, O_RDONLY);
    if (fd == -1) 
    {
        perror("open");
        return;
    }

    int line_start = 0, in_buffer = 0, amount;
    
    while (1) 
    {    
        if (mode && path == NULL) 
        {
            fprintf(stdout, "mysh> ");
            fflush(stdout);
        } 
        
        amount = read(fd, buff + in_buffer, BUFFSIZE - in_buffer);
        
        
        
        if (amount < 0) 
        {
            perror("read");
            break;
        }

        if (amount == 0 && in_buffer == 0) 
        {
            
            break;
        }

        in_buffer += amount;
        buff[in_buffer] = '\0';
        
    
        while (line_start < in_buffer)
         {
         
            int newline_pos = -1;
            for (int i = line_start; i < in_buffer; i++) 
            {
                if (buff[i] == '\n') {
                    newline_pos = i;
                    break;
                }
            }
            
       
            if (newline_pos == -1) 
            {
                // Move incomplete line to buffer start for next read
                if (line_start > 0) 
                {
                    int remaining = in_buffer - line_start;
                    if (remaining > 0) {
                        memmove(buff, buff + line_start, remaining);
                    }
                    in_buffer = remaining;
                    line_start = 0;
                }
                break;
            }
            
          
            // Tokenize this line
            int line_end = newline_pos;
            int token_start = line_start;
            
            while (token_start < line_end) 
            {
                // Skip whitespace
                while (token_start < line_end && isspace(buff[token_start])) 
                {
                    token_start++;
                }

                if (token_start >= line_end) break;
                
                // Find token end
                int token_end = token_start;
                while (token_end < line_end && !isspace(buff[token_end])) 
                {
                    token_end++;
                }
                
                int token_len = token_end - token_start;
                if (token_len > 0) {
                    char* token = malloc(token_len + 1);
                    memcpy(token, buff + token_start, token_len);
                    token[token_len] = '\0';
                    
              
                    
                    
                    if (strcmp(token, "|") == 0) {
                        if (commands[current_cmd]->pipe_count >= commands[current_cmd]->max_pipes) 
                        {
                            commands[current_cmd]->max_pipes *= 2;
                            int* temp = realloc(commands[current_cmd]->pipe_positions, sizeof(int) * commands[current_cmd]->max_pipes);
                            if (temp) commands[current_cmd]->pipe_positions = temp;
                        }
                        commands[current_cmd]->pipe_positions[commands[current_cmd]->pipe_count] = commands[current_cmd]->argc;
                        commands[current_cmd]->pipe_count++;
                        free(token);
                    }

                    else if (strcmp(token, "and") == 0 || strcmp(token, "or") == 0) 
                    {
                        if (operator_count >= max_operators) 
                        {
                            max_operators *= 2;
                            operators* temp = realloc(opr, sizeof(operators) * max_operators);
                            if (temp) opr = temp;
                        }
                        opr[operator_count].value = strcmp(token, "and") == 0 ? 1 : 0;
                        opr[operator_count].pos = current_cmd;
                        operator_count++;
                        free(token);
                    }
else if (strcmp(token, "<") == 0 || strcmp(token, ">") == 0) 
{
     // Check if there's a next token for the filename
    int next_token_start = token_end;
    while (next_token_start < line_end && isspace(buff[next_token_start])) 
    {
        next_token_start++;
    }
    
   
    
    if (next_token_start >= line_end) 
    {
        // No filename after redirection operator - syntax error!
        fprintf(stderr, "syntax error: no filename after %s\n", token);
        free(token);
        commands[current_cmd]->status = 1;
        token_start = token_end;
        continue;
    }

    int next_token_end = next_token_start;
    while (next_token_end < line_end && !isspace(buff[next_token_end])) 
    {
        next_token_end++;
    }
    
    
    int filename_len = next_token_end - next_token_start;
    char* filename = malloc(filename_len + 1);
    memcpy(filename, buff + next_token_start, filename_len);
    filename[filename_len] = '\0';
    
   
    
  
    if (strcmp(filename, "|") == 0 || strcmp(filename, "<") == 0 || 
        strcmp(filename, ">") == 0 || strcmp(filename, "and") == 0 || 
        strcmp(filename, "or") == 0) 
        
        {
        fprintf(stderr, "syntax error: expected filename after %s, got %s\n", token, filename);
        free(token);
        free(filename);
        
        commands[current_cmd]->status = 1;
        token_start = next_token_end;
        continue;
    }
    

    if (commands[current_cmd]->redir_count >= commands[current_cmd]->capacity) 
    {
        commands[current_cmd]->capacity *= 2;
        redirection** newredir = realloc(commands[current_cmd]->redirs,commands[current_cmd]->capacity * sizeof(redirection*));
        if (newredir) commands[current_cmd]->redirs = newredir;
    }
    
    redirection* redir = malloc(sizeof(redirection));
    redir->operator = token[0];
    redir->pos = commands[current_cmd]->argc;
    
    int fd_num = -1;
    if (commands[current_cmd]->argc > 0) {
        char* prev_token = commands[current_cmd]->argv[commands[current_cmd]->argc - 1];
        if (is_digit(prev_token) == 0) {
            fd_num = atoi(prev_token);
            free(commands[current_cmd]->argv[commands[current_cmd]->argc - 1]);
            commands[current_cmd]->argc--;
        }
    }

    if (fd_num == -1) 
    {
        fd_num = (token[0] == '>') ? STDOUT_FILENO : STDIN_FILENO;
    }
    redir->fd = fd_num;
    redir->filename = filename;  
    
    commands[current_cmd]->redirs[commands[current_cmd]->redir_count] = redir;
    commands[current_cmd]->redir_count++;
    
    free(token);
    
    // Skip the filename token in the main loop
    token_start = next_token_end;
    continue;  
}
                    else {
                    
                        
                        if (commands[current_cmd]->argc >= commands[current_cmd]->maxargv) 
                        {
                            commands[current_cmd]->maxargv *= 2;
                            char** new_argv = realloc(commands[current_cmd]->argv, commands[current_cmd]->maxargv * sizeof(char*));
                            if (new_argv) commands[current_cmd]->argv = new_argv;
                        }
                        commands[current_cmd]->argv[commands[current_cmd]->argc] = token;
                        commands[current_cmd]->argc++;
                    }
                }
                token_start = token_end;
            }
            

            if (commands[current_cmd]->argc > 0 && commands[current_cmd]->status == 0) 
            {
                commands[current_cmd]->argv[commands[current_cmd]->argc] = NULL;
               
                decide_exec(current_cmd);
            } 
            else if (commands[current_cmd]->status != 0) 
            {
               
                // Reset status for next command
                //commands[current_cmd]->status = 0;
            }
            
        
            current_cmd++;
            if (current_cmd >= INITIAL) 
            {
                INITIAL *= 2;
                command** new_commands = realloc(commands, INITIAL * sizeof(command*));
                if (new_commands) commands = new_commands;
            }

            if (current_cmd < INITIAL) 
            {
                commands[current_cmd] = get_cmd();
            }
            
            // Move to next line
            line_start = newline_pos + 1;
        }
        
     
        if (line_start >= in_buffer) {
            in_buffer = 0;
            line_start = 0;
        }
   
    }

    if (fd != STDIN_FILENO) 
    {
        close(fd);
    }

    sort(opr,operator_count);
    
  
    
}
void cleanup()
{
    if (commands == NULL) return;
    
    for (int cmd_idx = 0; cmd_idx <= current_cmd; cmd_idx++) 
    {
        if (commands[cmd_idx] == NULL) continue;
        
       
        if (commands[cmd_idx]->argv) {
            for (int arg_idx = 0; arg_idx < commands[cmd_idx]->argc; arg_idx++) 
            {
                if (commands[cmd_idx]->argv[arg_idx]) {
                    free(commands[cmd_idx]->argv[arg_idx]);
                }
            }
            free(commands[cmd_idx]->argv);
        }
        
       
        if (commands[cmd_idx]->pipe_positions) 
        {
            free(commands[cmd_idx]->pipe_positions);
        }
        
      
        if (commands[cmd_idx]->redirs) 
        {
            for (int r = 0; r < commands[cmd_idx]->redir_count; r++) 
            {
                if (commands[cmd_idx]->redirs[r]) 
                {
                    
                    if (commands[cmd_idx]->redirs[r]->filename) 
                    {
                        free(commands[cmd_idx]->redirs[r]->filename);
                    }
                   
                    free(commands[cmd_idx]->redirs[r]);
                }
            }
            free(commands[cmd_idx]->redirs);
        }
        
        free(commands[cmd_idx]);
    }
    free(commands);
    commands = NULL;
    
    
    if (opr) 
    {
        free(opr);
        opr = NULL;
    }
}

