#ifndef PARSER_H
#define PARSER_H

#include "shell.h"

// Structure for splitting command into tokens
typedef struct Split {
    char** arr;
    int cnt;
    int pcnt;
} splt;

// Function prototypes
splt Splitwise(char* str);
bool symbol(char* str);
int atomic(splt* List);
int cmd_group(splt* List);
int shell_cmd(splt* List);

#endif