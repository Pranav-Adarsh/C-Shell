#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <stdbool.h>
#include <dirent.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

// Global variables
extern pid_t fg_pgid;
extern char* fg_command;
extern char pwd[PATH_MAX];
extern char* theLOG[15];
extern int point;
extern int size;
extern int containslog;

// Background job structure
typedef struct {
    pid_t pid;
    char* command;
    int job_number;
    bool completed;
} BackgroundJob;

// Process tracking structure
typedef struct {
    pid_t pid;
    char* command;
    int status;
} ShellProcess;

extern BackgroundJob background_jobs[100];
extern int job_count;
extern int next_job_number;
extern ShellProcess shell_processes[100];
extern int process_count;

// Function prototypes
void cleanup_shell(void);
void check_background_jobs(void);
void check_process_states(void);
void loadhistory(char* history);

#endif