#pragma once 
#define START_BUF_SIZE 1024
#define TOKEN_SIZE 64
#define TOKEN_PARTERS " \t\a\r\n"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *readline(void);
char **split_line(char *line);