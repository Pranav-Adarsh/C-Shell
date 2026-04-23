#ifndef EXECUTE_H
#define EXECUTE_H

#include "shell.h"

// Function prototypes
char* join_args(char** args);
void execute(char** args, bool background, char* home, char* history);
void execute_pipeline(char** args, int n, bool background, char* home, char* history);
bool is_builtin_command(char* cmd);
void execute_builtin_in_pipeline(char** comms, char* home, char* history);

#endif