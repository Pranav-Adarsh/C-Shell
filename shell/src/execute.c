#include "execute.h"
#include "commands.h"
#include "parser.h"
#include "utils.h"

char* join_args(char** args) {
    if (args == NULL || args[0] == NULL) {
        return strdup("");
    }

    int total_len = 0;
    for (int i = 0; args[i] != NULL; i++) {
        total_len += strlen(args[i]);
        if (args[i+1] != NULL) {
            total_len++; 
        }
    }
    total_len++; 

    char* full_command = (char*)malloc(total_len * sizeof(char));
    if (full_command == NULL) {
        perror("malloc error in join_args");
        return NULL; 
    }
    
    full_command[0] = '\0';
    for (int i = 0; args[i] != NULL; i++) {
        strcat(full_command, args[i]);
        if (args[i+1] != NULL) {
            strcat(full_command, " ");
        }
    }

    return full_command;
}


bool is_builtin_command(char* cmd) {
    return (!strcmp(cmd, "hop") || 
            !strcmp(cmd, "reveal") || 
            !strcmp(cmd, "log") || 
            !strcmp(cmd, "activities") || 
            !strcmp(cmd, "fg") || 
            !strcmp(cmd, "bg") || 
            !strcmp(cmd, "ping"));
}

void execute_builtin_in_pipeline(char** comms, char* home, char* history) {
    splt List;
    List.cnt = 0;
    while (comms[List.cnt] != NULL) {
        List.cnt++;
    }
    List.arr = comms;
    List.pcnt = 0;

    if (!strcmp(comms[0],"hop")) {
        hop(&List, home);
    }
    else if (!strcmp(comms[0], "reveal")) {
        reveal(&List, home);
    }
    else if (!strcmp(comms[0], "log")) {
        logi(&List, home, history);
    }
    else if (!strcmp(comms[0], "activities")) {
        activities();
    }
    else if (!strcmp(comms[0], "ping")) {
        ping(&List);
    }
    else if (!strcmp(comms[0], "fg")) {
        fg_comm(List.arr);
    }
    else if (!strcmp(comms[0], "bg")) {
        bg_comm(List.arr);
    }
}

//COMMAND EXECUTION
void execute(char** args, bool background,char* home, char* history) {
    pid_t child = fork();

    if (child<0) {
        perror("fork");
    }
    else if (child == 0) {
        // Child process
        if (background) {
            setpgid(0, 0);
        }
        else {
            // Foreground process - set new process group
            setpgid(0, 0);
            tcsetpgrp(STDIN_FILENO, getpgid(0));
        }

        // Reset signal handlers to default in child
        signal(SIGINT, SIG_DFL);
        signal(SIGTSTP, SIG_DFL);
        signal(SIGTTIN, SIG_DFL);
        signal(SIGTTOU, SIG_DFL);

        // Count arguments and handle redirection
        int count = 0;
        while (args[count] != NULL) {
            count++;
        }
        
        RedirectionInfo redir = handle_redirection(args, &count);
       

        if (is_builtin_command(args[0])) {
            execute_builtin_in_pipeline(args, home, history);
            // Restore redirection before exit
            restore_redirection(&redir);
            exit(0);
        } else {
           // printf("executing\n");
            execvp(args[0], args);
            printf("Command not found!\n");
            // Restore redirection before exit
            restore_redirection(&redir);
            exit(1);
        }
        
    }
    else {
        if(process_count<100) {
            shell_processes[process_count].pid = child;
            shell_processes[process_count].command = strdup(args[0]);
            shell_processes[process_count].status = 1;
            process_count++;
        }
        if (background) {
            // Add to background jobs list
             if (job_count < 100) {
              
                char* full_command_str = join_args(args); 
                if (full_command_str == NULL) {
                    printf("Error: Failed to allocate memory for job command\n");
                } else {
                    background_jobs[job_count].pid = child;
                    background_jobs[job_count].command = full_command_str; 
                    background_jobs[job_count].job_number = next_job_number;
                    background_jobs[job_count].completed = false;
                
                    printf("[%d] %d\n", next_job_number, child);
                    job_count++;
                    next_job_number++;
                }
            } else {
                printf("Maximum background jobs reached\n");
            }
        } 
        else {
            // Foreground process - set process group and track
            setpgid(child, child);
            fg_pgid = child;
            if (fg_command) free(fg_command);
            fg_command = strdup(args[0]);

            int status;
            waitpid(child, &status, WUNTRACED);

            // Reset terminal control to shell
            tcsetpgrp(STDIN_FILENO, getpgid(0));
            fg_pgid = 0;
            free(fg_command);
            fg_command = NULL;

            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                // Process exited or was killed -> mark as done
                for (int i = 0; i<process_count; i++) {
                    if (shell_processes[i].pid==child) {
                        shell_processes[i].status=0;
                        break;
                    }
                }
            } 
            else if (WIFSTOPPED(status)) {
                // Process stopped (Ctrl+Z) - move to background
                for (int i=0; i<process_count; i++) {
                    if (shell_processes[i].pid == child) {
                        shell_processes[i].status=2;
                        break;
                    }
                }
                // Add to background jobs
                if (job_count < 100) {
              
                char* full_command_str = join_args(args); 
                if (full_command_str == NULL) {
                    printf("Error: Failed to allocate memory for job command\n");
                } else {
                    background_jobs[job_count].pid = child;
                    background_jobs[job_count].command = full_command_str; 
                    background_jobs[job_count].job_number = next_job_number;
                    background_jobs[job_count].completed = false;
                
                    printf("[%d] %d\n", next_job_number, child);
                    job_count++;
                    next_job_number++;
                }
            }
            }
        }
    }
    return;
}


void execute_pipeline(char** args, int n, bool background, char* home, char* history) {
    int pc = 0;
    int i = 0;
    while (args[i] != NULL) {
        if (!strcmp(args[i], "|")) {
            pc++;
        }
        i++;
    }

    int pipes[pc][2];
    for (int j = 0; j < pc; j++) {
        if (pipe(pipes[j]) < 0) {
            perror("pipe");
            return;
        }
    }

    int head = 0;
    int check = 0;
    int k = 0;
    pid_t first_child = -1;
    pid_t children[pc + 1]; // Store all child PIDs

    while (args[k] != NULL) {
        while (args[k] != NULL && strcmp(args[k], "|") != 0) k++;
        int pipend = k;

        int clen = pipend - head;
        char** comms = malloc((clen + 1) * sizeof(char*));
        int t = 0;
        for (int i = head; i < pipend; i++) {
            comms[t++] = strdup(args[i]); // Make a copy to avoid modifying original args
        }
        comms[t] = NULL;

        pid_t child = fork();

        if (child < 0) {
            perror("fork");
            // Free allocated memory
            for (int i = 0; comms[i] != NULL; i++) {
                free(comms[i]);
            }
            free(comms);
            return;
        }
        else if (child == 0) {
            if (background) {
                setpgid(0, 0);
            }

            // Set up pipe connections
            if (check > 0) {
                dup2(pipes[check - 1][0], STDIN_FILENO);
                close(pipes[check - 1][0]);
            }

            if (check < pc) {
                dup2(pipes[check][1], STDOUT_FILENO);
                close(pipes[check][1]);
            }

            // Close all pipe ends
            for (int i = 0; i < pc; i++) {
                if (i != check - 1) close(pipes[i][0]);
                if (i != check) close(pipes[i][1]);
            }

            // Handle redirection for this command
            int count = 0;
            while (comms[count] != NULL) {
                count++;
            }
            
            RedirectionInfo redir = handle_redirection(comms, &count);

            if (is_builtin_command(comms[0])) {
                execute_builtin_in_pipeline(comms, home, history);
                // Restore redirection and cleanup
                restore_redirection(&redir);
                for (int i = 0; comms[i] != NULL; i++) {
                    free(comms[i]);
                }
                free(comms);
                exit(0);
            } 
            else {
                // Execute external command
                execvp(comms[0], comms);
                printf("Command not found!\n");
                // Restore redirection and cleanup
                restore_redirection(&redir);
                for (int i = 0; comms[i] != NULL; i++) {
                    free(comms[i]);
                }
                free(comms);
                exit(1);
            }
        }
        else {
            children[check] = child;
            if (check == 0) {
                first_child = child;
            }
            
            // Free the copied command array in parent
            for (int i = 0; comms[i] != NULL; i++) {
                free(comms[i]);
            }
            free(comms);
        }

        head = k + 1;
        check++;
        if(args[k] == NULL) break;
        k++;
    }

    // Close all pipe ends in parent
    for (int i = 0; i < pc; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    if (background) {
        if (first_child != -1 && job_count < 100) {
            char* full_command_str = join_args(args); 
            if (full_command_str == NULL) {
                printf("Error: Failed to allocate memory for job command\n");
            } else {
                background_jobs[job_count].pid = first_child;
                background_jobs[job_count].command = full_command_str; 
                background_jobs[job_count].job_number = next_job_number;
                background_jobs[job_count].completed = false;
            
                printf("[%d] %d\n", next_job_number, first_child);
                job_count++;
                next_job_number++;
            }
        }
        
    } 
    else {
       
        for (int w = 0; w <= pc; w++) {
            int status;
            waitpid(children[w], &status, 0);
        }
    }

    return;
}