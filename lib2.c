#include "lib2.h"
#include "lib.h"
#include <unistd.h>
#include<stdlib.h>
#include<string.h>
#include <sys/wait.h>
#include<ctype.h>
#include<fcntl.h>

int last_command_status = 0;
/*

char* which(char* target) 
{
    int fd[2];
    if (pipe(fd) == -1) return NULL;
    
    pid_t pid = fork();
    if (pid == -1) 
    {
        close(fd[0]);
        close(fd[1]);
        return NULL;
    }
    
    if (pid == 0) 
    {
        // Child process - any changes here don't affect parent
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        
        execlp("which", "which", target, NULL);
        exit(EXIT_FAILURE);
    } 

    else 
    {
        // Parent process
        close(fd[1]);
        
        char buffer[BUFFSIZE];
        char* path = calloc(1, 1); // Start empty
        size_t len = 0;
        ssize_t bytes_read;
        
        while ((bytes_read = read(fd[0], buffer, BUFFSIZE)) > 0) 
        {
            char* temp = realloc(path, len + bytes_read + 1);
            if (!temp) {
                free(path);
                close(fd[0]);
                return NULL;
            }
            path = temp;
            memcpy(path + len, buffer, bytes_read);
            len += bytes_read;
            path[len] = '\0';
        }
        
        close(fd[0]);
        wait(NULL);
        
        // Remove newline
        if (len > 0 && path[len-1] == '\n') 
        {
            path[len-1] = '\0';
        }
        
        return path;
    }
}







*/

/*
redirection** get_redirection(command* cmd)
{
    
    redirection** redirs = calloc(cmd->redir_count,sizeof(redirection*));
    if (redirs == NULL) 
    {
        perror("failed allocation");
        return NULL;
    }

    for (int h = 0 ; h<cmd->redir_count;h++ )
    {
       //redir symbols can't be at the end
       if (cmd->redirs[h] == cmd->argc-1) 
       {
        continue;
       }
       redirs[h] = calloc(1,sizeof(redirection*));
       if (redirs[h] == NULL)
       {
        perror("failed allocation");
        return NULL;
       }

        //printf("%d ",cmd->redirs[h] );
        int left = (cmd->redirs[h])-1 , right = (cmd->redirs[h])+1;
        printf("!!%d %d %d\n",left,right,cmd->argc);
        if (left<0) left = 0;
            
            if (left !=0  && is_digit(cmd->argv[left]) == 0)
            {   
                int i = atoi( cmd->argv[left]); 
                
                redirs[h]->fd = i;
                if (right<cmd->argc)
                {
                    redirs[h]->filename = malloc(strlen(cmd->argv[right])* sizeof(char));
                    if (redirs[h]->filename == NULL)
                    {
                        perror("failed allocation");
                        return NULL;
                    }
                   strcpy(redirs[h]->filename , cmd->argv[right]);
                }
                else 
                {   
                    redirs[h]->filename = NULL; 
                }
                

            }
                
                

            
            else if (left == 0 || ( is_digit (cmd->argv [left]) == -1 ) )
            {
                //printf("hereee");
                int j = strcmp(cmd->argv[cmd->redirs[h]],">") == 0? 1: 0;
                //printf("##%d\n",j);
                 redirs[h]->fd = j;
                 
                if (right < cmd->argc)
                {
                    redirs[h]->filename = malloc(strlen(cmd->argv[right])* sizeof(char));
                    if (redirs[h]->filename == NULL)
                    {
                        perror("failed allocation");
                        return NULL;
                    }
                    strcpy ( redirs[h]->filename , cmd->argv[right]);
                }
                else redirs[h]->filename = NULL; 
                
            }
                
    }

    
    for (int h = 0;h<cmd->redir_count;h++)
    {
        if (redirs[h]!=NULL)
        {
 
        printf("%d %s\n",redirs[h]->fd, redirs[h]->filename == NULL? "NULL": redirs[h]->filename);
    
        }
       
    }
    
    
 return redirs;
}*/


void clean_redir(redirection** arr,int n)
{
    
    if (arr == NULL) return;
    for (int h = 0;h<n;h++)
    {
        if (arr[h]!=NULL)
        {
        
        free(arr[h]->filename);
        free(arr[h]);
        }

    
    }
   
    
}

void execute_simple(command* cmd) 
{     
    if (cmd == NULL || cmd->argc == 0 || cmd->argv[0] == NULL) 
    {
     
        cmd->status = 0;  
        return;
    }
    
    if (is_builtin(cmd->argv[0]))
    {
      
        if (strcmp(cmd->argv[0],"pwd") == 0)
        {
            if (cmd->argc == 1)
            {
                char* path = pwd();
                cmd->status = 0;
                printf("%s",path);
                free(path);
                return ;
            }
            else 
            {
                //fprintf(stderr, "invalid number of arguments\n");
                cmd->status = 1 ;
                return;
            }
            
        }

        else if (strcmp(cmd->argv[0],"which") == 0 || strcmp(cmd->argv[0],"cd") == 0 )
        {
            if (cmd->argc == 2 )
            {
                if (strcmp(cmd->argv[0],"which") == 0 )
                {   //printf("here");
                    char * dest = which (cmd->argv[1]);
                    printf("%s",dest);
                    cmd->status = dest !=NULL ? 0:1;
                    free(dest);
                }
                else if (strcmp(cmd->argv[0],"cd") == 0 )
                {
                    int result = cd(cmd->argv[1]);
                    cmd->status = result;
                }
            }
            else 
            {   cmd->status = 1;
                return ;
            }
        }

        else if (strcmp(cmd->argv[0],"die") == 0 ) 
        {
            die(cmd->argv);
        }

        else if (strcmp(cmd->argv[0],"exit") == 0 ) 
        {
            exitt();
        }
    }



      char** arr = cmd->argv;
      char* path = arr[0][0] != '/' ? which(arr[0])  : arr[0];
    

      if (path == NULL|| strlen(path) == 0)
      {
            //fprintf(stderr, "invalid path\n");
      }

      int status ;
      
      pid_t pid = fork();
     
      if (pid == 0)
      {
            status =  execv(path,arr);
      }

      else if (pid == -1)
      {
            printf("failed\n");
      }

      else 
      {     wait(&status);
            
            cmd->status = status;
            
      }
      
      free(path);
      
       
}

void execute_redirection(command *cmd)
{
    
    
    redirection** result = cmd->redirs;
   
    
    
    if (result != NULL) 
    {
        for (int h = 0; h < cmd->redir_count; h++)
        {
            if (result[h] != NULL)
            {   
                
                
                // Check if redirection has no filename (syntax error)
                if (result[h]->filename == NULL || strlen(result[h]->filename) == 0) {
                    fprintf(stderr, "syntax error: no filename after redirection operator\n");
                    cmd->status = 1;  // Set failure status
                    last_command_status = 1;
                    exit(EXIT_FAILURE);  
                }
                
                // Check if redirection position is beyond arguments (syntax error)
                if (result[h]->pos == cmd->maxargv) {
                    fprintf(stderr, "syntax error: redirection operator at end of command\n");
                    cmd->status = 1;
                    last_command_status = 1;
                    return;
                }
            }
        }
    }

    pid_t pid = fork();
    if (pid == -1)
    {
        perror("failed fork");
        return;
    }

    if (pid == 0)
    {
        // CHILD PROCESS
        for (int i = 0; i < cmd->redir_count; i++)
        {
            if (result[i] == NULL || result[i]->filename == NULL) 
            {
                continue;
            }
            
            int flags = (result[i]->fd == 0) ? O_RDONLY : (O_WRONLY | O_CREAT | O_TRUNC);
            int fldes = open(result[i]->filename, flags, 0640);
            if (fldes == -1)
            {
                perror("failed opening file");
                exit(EXIT_FAILURE);
            }

            if (dup2(fldes, result[i]->fd) == -1)
            {
                perror("dup2 failed");
                close(fldes);
                exit(EXIT_FAILURE);
            }

            close(fldes);
        }
        
        int path_needed = (cmd->argv[0][0] == '.' && cmd->argv[0][1] == '/')   ? 0 : 1;
        char *path = path_needed ? which(cmd->argv[0]) : cmd->argv[0];
        
        if (path == NULL) 
        {
            //fprintf(stderr, "invalid path: %s\n", cmd->argv[0]);
            exit(EXIT_FAILURE);
        }
        
        execv(path, cmd->argv);
        perror("execution failed");
        if (path_needed) free(path);
        exit(EXIT_FAILURE);
    }
    else 
    {
        int status;
        waitpid(pid, &status, 0);

        // Properly extract exit status
        if (WIFEXITED(status)) 
        {
            cmd->status = WEXITSTATUS(status);  
            last_command_status = (cmd->status == 0) ? 0 : 1;
           
        } 

        else 
        {
            cmd->status = 1;  
            last_command_status = 1;
           
        }
    }
}

void execute_pipe(command* cmd)
{
  

    // Separate the programs to execute
    int num_commands = cmd->pipe_count + 1;
    char*** to_execute = calloc(num_commands + 1, sizeof(char**));
    
    int start_pos = 0;
    for (int cmd_idx = 0; cmd_idx < num_commands; cmd_idx++) 
    {
        // Calculate the end position for this command
        int end_pos;
        if (cmd_idx < cmd->pipe_count) 
        {
            end_pos = cmd->pipe_positions[cmd_idx];  // End before the pipe
        } 
        else 
        {
            end_pos = cmd->argc;  // Last command goes to end
        }
        
        // Calculate number of arguments for this command
        int num_args = end_pos - start_pos;
        
        to_execute[cmd_idx] = calloc(num_args + 1, sizeof(char*));
        
      
        for (int arg_idx = 0; arg_idx < num_args; arg_idx++) 
        {
            to_execute[cmd_idx][arg_idx] = malloc(strlen(cmd->argv[start_pos + arg_idx]) + 1);
            strcpy(to_execute[cmd_idx][arg_idx], cmd->argv[start_pos + arg_idx]);
          
        }
        to_execute[cmd_idx][num_args] = NULL;  
        start_pos = end_pos;  
    }

    // Execution
    int* fd = calloc(2 * (num_commands - 1), sizeof(int));
    pid_t* pids = calloc(num_commands, sizeof(pid_t));

    if (fd == NULL || pids == NULL) 
    {
        perror("malloc failed");
        if (fd) free(fd);
        if (pids) free(pids);

       
        for (int cmd_idx = 0; cmd_idx < num_commands; cmd_idx++) 
        {
            if (to_execute[cmd_idx]) {
                for (int arg_idx = 0; to_execute[cmd_idx][arg_idx] != NULL; arg_idx++) 
                {
                    free(to_execute[cmd_idx][arg_idx]);
                }
                free(to_execute[cmd_idx]);
            }
        }
        free(to_execute);
        return;
    }

    // Create pipes
    for (int i = 0; i < num_commands - 1; i++) {
        if (pipe(fd + (i * 2)) == -1) 
        {
            perror("failed pipe");
            free(fd);
            free(pids);
            // Cleanup to_execute
            for (int cmd_idx = 0; cmd_idx < num_commands; cmd_idx++) 
            {
                if (to_execute[cmd_idx]) {
                    for (int arg_idx = 0; to_execute[cmd_idx][arg_idx] != NULL; arg_idx++) 
                    {
                        free(to_execute[cmd_idx][arg_idx]);
                    }
                    free(to_execute[cmd_idx]);
                }
            }
            free(to_execute);
            return;
        }
    }

    // Fork and execute
    for (int i = 0; i < num_commands; i++) 
    {
        pids[i] = fork();
        
        if (pids[i] == -1) 
        {
            perror("fork failed");
            continue;
        }
        
        if (pids[i] == 0) 
        {
            
            if (i > 0) 
            {
                dup2(fd[(i-1)*2], STDIN_FILENO);  
            }

            if (i < num_commands - 1) 
            {
                dup2(fd[(2*i)+1], STDOUT_FILENO);  
            }
            
            for (int h = 0; h < 2 * (num_commands - 1); h++) {
                close(fd[h]);
            }
            
            if (strcmp(to_execute[i][0], "pwd") == 0) 
            {   
                char* dir = pwd();
                if (dir) {
                    printf("%s\n", dir);
                    free(dir);
                    exit(0);
                }
                exit(1);
            }
            else if (strcmp(to_execute[i][0], "cd") == 0) 
            {
 
                if (to_execute[i][1] == NULL || to_execute[i][2] != NULL) 
                {
                    fprintf(stderr, "cd: wrong number of arguments\n");
                    exit(1);
                }

                int result = cd(to_execute[i][1]);
                if (result != 0) 
                {
                    fprintf(stderr, "cd: failed to change directory\n");
                }
                exit(result);
            }

            else if (strcmp(to_execute[i][0], "which") == 0) 
            {
                
                if (to_execute[i][1] == NULL || to_execute[i][2] != NULL) 
                {
                    exit(1);  
                }
                // Check if it's a builtin
                if (is_builtin(to_execute[i][1])) 
                {
                    exit(1);  // Fail for builtins
                }

                char* path = which(to_execute[i][1]);
                if (path) 
                {
                   
                    free(path);
                    exit(0);
                }
                exit(1);
            }
            else if (strcmp(to_execute[i][0], "exit") == 0) 
            {
                
                exitt();
            }

            else if (strcmp(to_execute[i][0], "die") == 0) 
            {   die(to_execute[i]);
                
            }

            
            else 
            {
                int path_needed = 1;
                if ((to_execute[i][0][0] == '.' && to_execute[i][0][1] == '/') || (to_execute[i][0][0] == '/')) 
                {
                    path_needed = 0;  
                }
                
                char* path = path_needed ? which(to_execute[i][0]) : to_execute[i][0];
                
                if (path == NULL) 
                {
                    fprintf(stderr, "Command not found: %s\n", to_execute[i][0]);
                    exit(EXIT_FAILURE);
                }
                
                execv(path, to_execute[i]);
                perror("execv failed");
                
              
                if (path_needed && path) {
                    free(path);
                }
                exit(EXIT_FAILURE);  // CRITICAL: exit if execv fails
            }
        }
    }

    // PARENT PROCESS - close all pipes
    for (int h = 0; h < 2 * (num_commands - 1); h++) 
    {
        close(fd[h]);
    }

    // Wait for all children
    int last_status = 1;
    int exit_found = 0;
    for (int h = 0; h < num_commands; h++) 
    {
        if (pids[h] > 0) 
        {
            int status;
            waitpid(pids[h], &status, 0);
            
     
            if (strcmp(to_execute[h][0], "exit") == 0) 
            {
                exit_found = 1;
            }
            
            if (h == num_commands - 1) 
            {  
                if (WIFEXITED(status)) 
                {
                    last_status = WEXITSTATUS(status);
                }
            }
        }
    }
    
    cmd->status = (last_status == 0) ? 0 : 1;

    free(fd);
    free(pids);

    // Cleanup
    for (int cmd_idx = 0; cmd_idx < num_commands; cmd_idx++) 
    {
        for (int arg_idx = 0; to_execute[cmd_idx][arg_idx] != NULL; arg_idx++) 
        {
            free(to_execute[cmd_idx][arg_idx]);
        }
        free(to_execute[cmd_idx]);
    }
    free(to_execute);
    

    if (exit_found) 
    {
        exitt();
    }
}
void decide_exec(int h)
{
        if (h>0)
        {
                int prev = h-1;
                int m = search (opr,h);
                //printf("##%d \n",m);
                if (m == -1)
                    {
                       execute(commands[h]);
                    }

                else 
                { 

                if (opr[m].value == 1 && commands[prev]->status == 0) execute(commands[h]);
                else if (opr[m].value == 0 && commands[prev]->status !=0) execute(commands[h]);
                }
        }

        else
            { 
                execute(commands[h]);
            }
        
        
        
printf("\n");
}

char* pwd()
{
    size_t n = 1000;
    char* current_dir = calloc(n+1,sizeof(char));
    if (current_dir == NULL) 
    {   fprintf(stderr,"failed allocation\n");
        return NULL;
    }
    getcwd(current_dir,n);
    return current_dir;
}

int cd (char* destination) 
{
    int status = chdir (destination);
    return status;
}

void exitt()
{

    if (isatty(STDIN_FILENO) == 1)
    {
        fprintf(stdout, "mysh: exiting my shell\n");
        fflush(stdout);
    }
    exit(EXIT_SUCCESS);
}

void die(char** arr)
{
  for(int i = 1; arr[i];i++ ) printf("%s ",arr[i]);
  printf("\n");
  exit(EXIT_FAILURE);
}

int is_builtin(const char* cmd) 
{
    return (strcmp(cmd, "cd") == 0 || strcmp(cmd, "pwd") == 0 ||
            strcmp(cmd, "which") == 0 || strcmp(cmd, "exit") == 0 ||
            strcmp(cmd, "die") == 0);
}


void execute(command* cmd )
{

if (cmd == NULL) return;


if (!is_builtin(cmd->argv[0]))
{   char* path = which(cmd->argv[0]);
    if (path == NULL) 
    {   cmd->status =1;
        
        return;
    }
    free(path);
}

else if (is_builtin(cmd->argv[0]))
{   
    
    
    // execute_simple(cmd);
     
    if (cmd->pipe_count == 0 && cmd->redir_count == 0) execute_simple(cmd);
    else if(cmd->redir_count>0) 
        {
            execute_redirection(cmd);

        }

    else if (cmd->pipe_count>0) execute_pipe(cmd);
    
}

if (cmd->argc == 0) 
{
       
        cmd->status = 0;  
        return;
}

if (cmd->argc == 1 && strcmp(cmd->argv[0],"exit") == 0) 
    {  
        exitt();
    }

else if (strcmp(cmd->argv[0],"die") == 0) 
    {   
        die(cmd->argv);
    }



else if (cmd->argc == 1 && strcmp(cmd->argv[0],"pwd") == 0 ) 
{   

    char* current_dir = pwd();
    
    if (current_dir!= NULL)
    {   cmd->status = 0;
       
        free(current_dir);
    }
    
}

else if (cmd->argc == 2 && strcmp(cmd->argv[0],"cd") == 0 ) 
{   

    cmd->status = cd(cmd->argv[1]);
    
    if (cmd->status!= 0)
    {   
        fprintf(stderr,"failed to change to the desired directory\n");
        //exit(EXIT_FAILURE);
    }
    
    
}

else if (cmd->argc == 2 && strcmp(cmd->argv[0],"which") == 0 ) 
{   
    
    char* destination = which(cmd->argv[1]);
    
    if (destination!= NULL)
    {   
        cmd->status = 0;
    }
    else 
    {
        printf("failed");
    }
    free(destination);
    
}


else if (cmd->pipe_count == 0 && cmd->redir_count == 0) execute_simple(cmd);
else if(cmd->redir_count>0) 
    {
        execute_redirection(cmd);

    }

else if (cmd->pipe_count>0) execute_pipe(cmd);


}

