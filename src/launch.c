#include <unistd.h>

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
