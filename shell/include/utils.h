#ifndef UTILS_H
#define UTILS_H

#include "shell.h"

// Function prototypes
int cmpfunc(const void *a, const void *b);

typedef struct {
    int stdin_fd;
    int stdout_fd;
    bool redirected;
} RedirectionInfo;

RedirectionInfo handle_redirection(char** args, int* count);
void restore_redirection(RedirectionInfo* redir);
BackgroundJob* find_job_by_job_num(int job_num);
ShellProcess* find_process_status_by_pid(pid_t pid);
BackgroundJob* get_most_recent_active_job();
void handle_job_termination(pid_t pid);
void handle_job_stop(pid_t pid, char* command);



#endif