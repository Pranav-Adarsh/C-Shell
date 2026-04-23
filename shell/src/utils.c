#include "utils.h"

RedirectionInfo handle_redirection(char** args, int* count) {
    RedirectionInfo redir = {-1, -1, false};
    int i = 0;
    
    while (i < *count) {
        if (args[i] == NULL) {
            i++;
            continue;
        }
        
        if (!strcmp(args[i], "<")) {
            if (args[i + 1] == NULL) {
                printf("No such file or directory\n");
                return redir;
            }
            
            // Save original stdin
            if (redir.stdin_fd == -1) {
                redir.stdin_fd = dup(STDIN_FILENO);
            }
            
            int fd = open(args[i + 1], O_RDONLY);
            if (fd < 0) {
                printf("No such file or directory\n");
                return redir;
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
            redir.redirected = true;
            
            // Remove redirection tokens
            for (int j = i; j < *count - 2; j++) {
                args[j] = args[j + 2];
            }
            args[*count - 2] = NULL;
            args[*count - 1] = NULL;
            *count -= 2;
            continue;
        }
        else if (!strcmp(args[i], ">")) {
            if (args[i + 1] == NULL) {
                printf("No such file or directory\n");
                return redir;
            }
            
            // Save original stdout
            if (redir.stdout_fd == -1) {
                redir.stdout_fd = dup(STDOUT_FILENO);
            }
            
            int fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                printf("Unable to create file for writing\n");
                return redir;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            redir.redirected = true;
            
            // Remove redirection tokens
            for (int j = i; j < *count - 2; j++) {
                args[j] = args[j + 2];
            }
            args[*count - 2] = NULL;
            args[*count - 1] = NULL;
            *count -= 2;
            continue;
        }
        else if (!strcmp(args[i], ">>")) {
            if (args[i + 1] == NULL) {
                printf("No such file or directory\n");
                return redir;
            }
            
            // Save original stdout
            if (redir.stdout_fd == -1) {
                redir.stdout_fd = dup(STDOUT_FILENO);
            }
            
            int fd = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0) {
                printf("Unable to create file for writing\n");
                return redir;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            redir.redirected = true;
            
            // Remove redirection tokens
            for (int j = i; j < *count - 2; j++) {
                args[j] = args[j + 2];
            }
            args[*count - 2] = NULL;
            args[*count - 1] = NULL;
            *count -= 2;
            continue;
        }
        i++;
    }
    
    return redir;
}

void restore_redirection(RedirectionInfo* redir) {
    if (redir->redirected) {
        if (redir->stdin_fd != -1) {
            dup2(redir->stdin_fd, STDIN_FILENO);
            close(redir->stdin_fd);
        }
        if (redir->stdout_fd != -1) {
            dup2(redir->stdout_fd, STDOUT_FILENO);
            close(redir->stdout_fd);
        }
    }
}

int cmpfunc(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

BackgroundJob* find_job_by_job_num(int job_num) {
    for (int i = 0; i < job_count; i++) {
        if (background_jobs[i].job_number == job_num && !background_jobs[i].completed) {
            return &background_jobs[i];
        }
    }
    return NULL; 
}

ShellProcess* find_process_status_by_pid(pid_t pid) {
    for (int i = 0; i < process_count; i++) {
        if (shell_processes[i].pid == pid) {
            return &shell_processes[i];
        }
    }
    return NULL;
}

BackgroundJob* get_most_recent_active_job() {
    for (int i = job_count - 1; i >= 0; i--) {
        if (!background_jobs[i].completed) {
            ShellProcess* proc = find_process_status_by_pid(background_jobs[i].pid);
            if (proc && proc->status > 0) { 
                return &background_jobs[i];
            }
        }
    }
    return NULL;
}
