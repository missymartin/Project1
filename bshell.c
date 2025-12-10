#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMAND_LINE_LEN 1024
#define MAX_COMMAND_LINE_ARGS 128 

char prompt[] = "> ";
char delimiters[] = " \t\r\n";
extern char **environ;
char cwd[MAX_COMMAND_LINE_LEN];
pid_t global_pid = 0;

void alarm_handler(int alarm_sig){
  if(global_pid>0){
    kill(global_pid, SIGKILL);
    //printf("\nProcess terminated after 10 seconds.\n");
    global_pid = 0;
  }
}


int main() {
    // Stores the string typed into the command line.
    char command_line[MAX_COMMAND_LINE_LEN];
    char cmd_bak[MAX_COMMAND_LINE_LEN];
  
    // Stores the tokenized command line input.
    char *arguments[MAX_COMMAND_LINE_ARGS];
    
    // signal handeling
    signal(SIGINT, SIG_IGN);
    signal(SIGALRM, alarm_handler);


    while (true) {
      
        do{ 
            // Print the shell prompt.
            if(getcwd(cwd, sizeof(cwd)) != NULL){
              printf("%s %s",cwd, prompt);
            }
            else{printf("getcwd error");} //FIXTHISLATER
            fflush(stdout);

            // Read input from stdin and store it in command_line. If there's an
            // error, exit immediately. (If you want to learn more about this line,
            // you can Google "man fgets")
        
            if ((fgets(command_line, MAX_COMMAND_LINE_LEN, stdin) == NULL) && ferror(stdin)) {
                fprintf(stderr, "fgets error");
                exit(0);
            }
 
        }while(command_line[0] == 0x0A);  // while just ENTER pressed
        command_line[strlen(command_line) - 1] = '\0';
      
        // If the user input was EOF (ctrl+d), exit the shell.
        if (feof(stdin)) {
            printf("\n");
            fflush(stdout);
            fflush(stderr);
            return 0;
        }

        //tokenize
        char *tokened_input = strtok(command_line, " ");
        int token_index = 0;
        while(tokened_input != NULL){
          if(tokened_input[0] == '$'){
            char *token_var = tokened_input+1;
            tokened_input = getenv(token_var);
          }
          arguments[token_index++] = tokened_input;
          tokened_input = strtok(NULL, " ");
        }
        arguments[token_index] = NULL;


        //background processes
        bool background_running = false;
        if(token_index > 0 && strcmp(arguments[token_index-1], "&") == 0){
          background_running = true;
          arguments[token_index-1] = NULL;
        }

        // Built in Commands ///
        //echo
        if(arguments[0] != NULL && strcmp(arguments[0], "echo") == 0){
          int i;
          for(i = 1; i<token_index; i++){printf("%s ", arguments[i]);}
          printf("\n");
          continue;
        }
        //cd
        if(arguments[0] != NULL && strcmp(arguments[0], "cd") == 0){
          if(arguments[1] == NULL){
            char *home = getenv("HOME");
            if(home!= NULL){
              if(home != NULL && chdir(home) != 0){
                perror("cd error");
              }
            }
          }
          else{
            if(chdir(arguments[1]) != 0){
                perror("cd error");
              }
              }
          continue;
        }
        //pwd
        if(arguments[0] != NULL && strcmp(arguments[0], "pwd") == 0){
          if(getcwd(cwd, sizeof(cwd)) != NULL){
            printf("%s",cwd);
            printf("\n");
          }
          continue;
        }
        //env
        if(arguments[0] != NULL && strcmp(arguments[0], "env") == 0){
          if(arguments[1] == NULL){
            int i;
            for(i=0; environ[i]!=NULL;i++){
              printf("%s \n", environ[i]);
            }
          }
          else{
            printf("%s \n", getenv(arguments[1]));
            }
          continue;
        }

        //set env
        if(arguments[0] != NULL && strcmp(arguments[0], "setenv") == 0){
          if(arguments[1] == NULL){
            perror("No env variable to set");
          }
          else{
            char *var_value = strdup(arguments[1]);
            if (putenv(var_value) != 0){
              perror("Set Env Var failed.");
            }
          }
          continue;
          }

        //exit
        if(arguments[0] != NULL && strcmp(arguments[0], "exit") == 0){
          exit(EXIT_SUCCESS);
        }


        // Non Built in Functions

        // forking

        pid_t pid = fork();
        if(pid == 0){
          signal(SIGINT, SIG_DFL);
          execvp(arguments[0], arguments);
          // if it returns there was an error
          perror("Child Process");
          fprintf(stderr, "An error occurred.\n");
          exit(1);
        }
        else{
          if(!background_running){
          //wait and check for errors
          global_pid = pid;
          alarm(10);

          int status;
          waitpid(pid, &status, 0);
          
          alarm(0);
          global_pid = 0;
          }
         else{ printf("background running \n");}
    
        }


        // TODO:
        // 
        
			  // 0. Modify the prompt to print the current working directory
			  
			
        // 1. Tokenize the command line input (split it on whitespace)
    
      
        // 2. Implement Built-In Commands
      
    
        // 3. Create a child process which will execute the command line input

  
        // 4. The parent process should wait for the child to complete unless its a background process
      
      
        // Hints (put these into Google):
        // man fork
        // man execvp
        // man wait
        // man strtok
        // man environ
        // man signals
        
        // Extra Credit
        // man dup2
        // man open
        // man pipes
    }
    // This should never be reached.
    return -1;
}