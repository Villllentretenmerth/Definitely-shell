#include "src/linework.h"

char **split_line(char *line){
    int buffsize = TOKEN_SIZE, pos = 0;
    char **tokens = (char *)malloc(buffsize * sizeof(char *));
    char *token;

    if (!tokens){
        fprintf(stderr, "allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, TOKEN_PARTERS);
    while (token != NULL){
        tokens[pos] = token;
        pos++;

        if (pos >= buffsize){
            buffsize *= 2;
            tokens = realloc(tokens, buffsize * sizeof(char *));
            if(!tokens){
                fprintf(stderr, "reallocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, TOKEN_PARTERS);
    }

    tokens[pos] = NULL;
    return tokens;  
}