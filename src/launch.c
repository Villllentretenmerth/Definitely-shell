#include <unistd.h>
#include "launch.h"
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>

int sh_launch(char **args){
	pid_t pid, ppid;
	int status = 0;
    
	pid = fork();
	if (pid == 0){
	    if (execvp(args[0], args) == -1){
            perror("dsh");
        }
        exit(EXIT_FAILURE);
	}
    else if(pid < 0){
        perror("dsh");
    }
    else{
        do{
            ppid = waitpid(pid, &status, WUNTRACED);
        }
        while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }   

    return 1;
}

char *builtins[] = {"cd", "help", "exit"};

int (*builtin_func[])(char **) = {&dsh_cd, &dsh_help, &dsh_exit};

int dsh_cnt_builtins(){
    return sizeof(builtins) / 8;
}

int dsh_cd(char **args){
    if (args[1] == NULL){
        fprintf(stderr, "expected args to \"cd\"\n");
    }
    else{
        if(chdir(args[1]) != 0){
            perror("dsh");
        }
    }

    return 1;
}

int dsh_help(char **args){
    printf("These shell commands are defined internally:\n");

    for (int i = 0; i < dsh_cnt_builtins(); i++){
        printf("    %s\n", builtins[i]);
    }

    return 1;
}

int dsh_exit(char **args){
    return 0;
}

int dsh_execute(char **args){

    if (args[0] == NULL){
        return 1;
    }

    for (int i = 0; i < dsh_cnt_builtins(); i++){
        if (strcmp(args[0], builtins[i]) == 0){
            return (*builtin_func[i])(args);
        }
    }

    return sh_launch(args);
}
