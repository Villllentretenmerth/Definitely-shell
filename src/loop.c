#include "loop.h"
#include "launch.h"

void common_loop(void){
    char *line;
    char **args;
    int status;

    do{
        printf("* ");
        line = readline();
        args = split_line(line);
        status = dsh_execute(args);
        

        free(line);
        free(args);
    }
    while (status);
}
