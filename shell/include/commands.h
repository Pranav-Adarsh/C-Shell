#ifndef COMMANDS_H
#define COMMANDS_H

#include "shell.h"
#include "parser.h"

// Function prototypes
void hop(splt* List, char* home);
void reveal(splt* List, char* home);
void logi(splt* List, char* home, char* history);
void activities(void);
void ping(splt* List);
void fg_comm(char** args);
void bg_comm(char** args);

// Helper functions for reveal command
void lflag(const char* path);
void aflag(const char* path);
void alflag(const char* path);
void noflag(const char* path);

#endif