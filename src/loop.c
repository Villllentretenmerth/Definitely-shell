#include "src/loop.h"

void common_loop(void){
    char *line;
    char **args;
    int status;

    do{
        printf("* ");
        line = readline();
        args = split_line(line);
        status = 0;

    }
    while (status);
}