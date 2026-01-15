#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

int main()
{
    char input_buffer[MAX_CMD_LEN]; 
    char *args[MAX_ARGS];          
    char *token;
    char command_path[MAX_CMD_LEN];

    while (1)
    {
        printf("mini_bash> ");
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL)
        {
            break;
        }

        
        input_buffer[strcspn(input_buffer, "\n")] = 0;

     
        int arg_count = 0;
        token = strtok(input_buffer, " ,\t");
        while (token != NULL && arg_count < MAX_ARGS - 1)
        {
            args[arg_count] = token;
            token = strtok(NULL, " ,\t");
            arg_count++;
        }
        args[arg_count] = NULL; 

        if (args[0] == NULL)
        {
            continue;
        }
        if (strcmp(args[0], "exit") == 0)
        {
            exit(0); 
        }
        else if (strcmp(args[0], "cd") == 0)
        {
            if (args[1] == NULL)
            {
                fprintf(stderr, "cd: missing argument\n");
            }
            else
            {
                if (chdir(args[1]) != 0)
                {
                    perror("cd failed");
                }
            }
            else
            {
                int found = 0;

               
                char *home_dir = getenv("HOME");
                if (home_dir != NULL)
                {
                    
                    snprintf(command_path, MAX_CMD_LEN, "%s/%s", home_dir, args[0]);
                
                    if (access(command_path, X_OK) == 0)
                    {
                        found = 1;
                    }
                }

              
                if (!found)
                {
                    snprintf(command_path, MAX_CMD_LEN, "/bin/%s", args[0]);
                    if (access(command_path, X_OK) == 0)
                    {
                        found = 1;
                    }
                }

                
                if (!found)
                {
                    printf("[%s]: Unknown Command\n", args[0]); 
                }
                else
                {
                  
                    pid_t pid = fork();

                    if (pid < 0)
                    {
                        perror("fork failed");
                    }
                    else if (pid == 0)
                    {
                       
                        execv(command_path, args);

                      
                        perror("execv failed"); 
                        exit(1);                
                    }
                    else
                    {
                      
                        int status;
                        wait(&status); 

                       
                        if (WIFEXITED(status))
                        {
                            printf("Command executed successfully, exit code: %d\n", WEXITSTATUS(status));
                        }
                    }
                }
            }
        }
        return 0;
    }
}