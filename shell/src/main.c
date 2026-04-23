#include "shell.h"
#include "parser.h"
#include "commands.h"
#include "execute.h"
#include "signals.h"
#include "utils.h"
#include <pwd.h>

// Global variable definitions
pid_t fg_pgid = 0;
char* fg_command = NULL;
char pwd[PATH_MAX] = "";
char* theLOG[15];
int point = 0;
int size = 0;
int containslog = 0;

BackgroundJob background_jobs[100];
int job_count = 0;
int next_job_number = 1;

ShellProcess shell_processes[100];
int process_count = 0;

void check_background_jobs() {
    int status;
    pid_t pid;
    
    while ((pid=waitpid(-1, &status, WNOHANG))>0) {
        for (int i=0; i<job_count; i++) {
            if (background_jobs[i].pid == pid && !background_jobs[i].completed) {
                background_jobs[i].completed = true;
                
                if (WIFEXITED(status)) {
                    printf("%s with pid %d exited normally\n",background_jobs[i].command, pid);
                } 
                else if (WIFSIGNALED(status)) {
                    printf("%s with pid %d exited abnormally\n",background_jobs[i].command, pid);
                }

                for (int j=0; j<process_count; j++) {
                    if (shell_processes[j].pid == pid) {
                        shell_processes[j].status = 0;
                        break;
                    }
                }
                
                // Clean up completed job
                free(background_jobs[i].command);
                
                // Shift remaining jobs
                for (int j = i; j < job_count - 1; j++) {
                    background_jobs[j] = background_jobs[j + 1];
                }
                job_count--;
                break;
            }
        }
    }
}

void check_process_states() {
    int status;
    pid_t pid;
    
    for (int i=0; i<process_count;i++) {
        if (shell_processes[i].status!=0) {
            pid = waitpid(shell_processes[i].pid, &status, WNOHANG | WUNTRACED);
            
            if (pid>0) {
                if (WIFEXITED(status) || WIFSIGNALED(status)) {
                    // Process terminated
                    shell_processes[i].status = 0;
                }
                else if (WIFSTOPPED(status)) {
                    // Process stopped
                    shell_processes[i].status = 2;
                }
                else if (WIFCONTINUED(status)) {
                    // Process running
                    shell_processes[i].status = 1;
                }
            }
        }
    }
    
    int w = 0;
    for (int i=0; i<process_count; i++) {
        if (shell_processes[i].status != 0) {
            shell_processes[w] = shell_processes[i];
            w++;
        } 
        else{
            free(shell_processes[i].command);
        }
    }
    process_count = w;
}

void loadhistory(char* history){
    FILE* f = fopen(history, "r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            line[strcspn(line, "\n")] = '\0'; 
            theLOG[(point+size)%15] = strdup(line);
            size++;
        }
        fclose(f);
    }
    return;
}

void cleanup_shell() {
    if(fg_command) free(fg_command);
    for (int i = 0; i < process_count; i++) {
        free(shell_processes[i].command);
    }
    for (int i = 0; i < job_count; i++) {
        free(background_jobs[i].command);
    }
}


int main() {
    char home[PATH_MAX];
    char cwd[PATH_MAX];
    char hostname[PATH_MAX];
    char* user;
    
    struct passwd *pw = getpwuid(getuid());
    if (pw == NULL) {
        fprintf(stderr, "Could not get username\n");
        return 1;
    }
    user = pw->pw_name;
    
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        perror("gethostname");
        return 1;
    }

    if (getcwd(home, sizeof(home)) == NULL) {
        perror("getcwd");
        return 1;
    }

    // Initialize log array
    for (int i = 0; i < 15; i++) {
        theLOG[i] = NULL;
    }
     
    char *history = malloc(strlen(home) + strlen("/LOGhistory") + 1);
    if (!history) {
        perror("malloc");
        return 1;
    }
    sprintf(history, "%s/LOGhistory", home);

    loadhistory(history);
    
    // Initialize background jobs
    for (int i = 0; i < 100; i++) {
        background_jobs[i].pid = 0;
        background_jobs[i].command = NULL;
        background_jobs[i].job_number = 0;
        background_jobs[i].completed = false;
    }

    setup_signal_handlers();

    while (1) {
        check_background_jobs();
        check_process_states();

        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            free(history);
            return 1;
        }

        // Display prompt
        if (strncmp(cwd, home, strlen(home)) == 0) {
            if (cwd[strlen(home)] == '\0') {
                printf("<%s@%s:~> ", user, hostname);
            } else {
                printf("<%s@%s:~%s> ", user, hostname, cwd + strlen(home));
            }
        } else {
            printf("<%s@%s:%s> ", user, hostname, cwd);
        }

        char input[256];
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = '\0';
            
            // Skip empty commands
            if (strlen(input) == 0) {
                continue;
            }
            
            splt Listi = Splitwise(input);
            if (!shell_cmd(&Listi)) {
                printf("Invalid Syntax!\n");
                // Free the parsed tokens
                for (int i = 0; i<Listi.cnt; i++) {
                    free(Listi.arr[i]);
                }
                free(Listi.arr);
                continue;
            }
            
            // Free the validation parse
            for (int i=0; i <Listi.cnt; i++) {
                free(Listi.arr[i]);
            }
            free(Listi.arr);
            
            char *saveptr1 = NULL;
            char *segment = strtok_r(input, ";", &saveptr1);

            while (segment != NULL) {
                char* ptr = segment;
                while (*ptr != '\0') {
                    bool background = false;
                    char* amp_ptr = strchr(ptr, '&');
                    
                    char* cmd_end;
                    if (amp_ptr != NULL) {
                        background = true;
                        cmd_end = amp_ptr;
                    } 
                    else {
                        cmd_end = ptr + strlen(ptr);
                    }

                    int len = cmd_end - ptr;
                    char sub_cmd[len + 1];
                    strncpy(sub_cmd, ptr, len);
                    sub_cmd[len] = '\0';
                    
                    char* cmd = sub_cmd;
                    while (*cmd == ' ' || *cmd == '\t') cmd++;
                    int cmd_len = strlen(cmd);
                    while (cmd_len > 0 && (cmd[cmd_len-1] == ' ' || cmd[cmd_len-1] == '\t')) {
                        cmd[--cmd_len] = '\0';
                    }

                    if (strlen(cmd) > 0) {
                        splt List = Splitwise(cmd);

                        bool has_pipe = false;
                        for (int i = 0; i < List.cnt; i++) {
                            if (strcmp(List.arr[i], "|") == 0) {
                                has_pipe = true;
                                break;
                            }
                        }

                        if (!containslog && List.cnt > 0) {
                            if (size == 0 || strcmp(input, theLOG[(point + size - 1) % 15]) != 0) {
                                if (size < 15) {
                                    theLOG[(point + size) % 15] = strdup(input);
                                    FILE* f = fopen(history, "a");
                                    if (f) {
                                        fprintf(f, "%s\n", input);
                                        fclose(f);
                                    }
                                    size++;
                                } 
                                else if (size == 15) {
                                    free(theLOG[point]);
                                    theLOG[point] = strdup(input);
                                    point = (point + 1) % 15;
                                    FILE* f = fopen(history, "w");
                                    if (f) {
                                        for (int i = 0; i < size; i++) {
                                            int idx = (point + i) % 15;
                                            fprintf(f, "%s\n", theLOG[idx]);
                                        }
                                        fclose(f);
                                    }
                                }
                            }
                        }
                        containslog = 0;

                        if (List.cnt > 0) {
                            if (has_pipe) {
                                execute_pipeline(List.arr, List.cnt, background, home, history);
                            } 
                            else if (is_builtin_command(List.arr[0])) {
                                RedirectionInfo redir = handle_redirection(List.arr, &List.cnt);
                                
                                if (!strcmp(List.arr[0], "hop")) {
                                    hop(&List, home);
                                } 
                                else if (!strcmp(List.arr[0], "reveal")) {
                                    reveal(&List, home);
                                }
                                else if (!strcmp(List.arr[0], "log")) {
                                    logi(&List, home, history);
                                } 
                                else if (!strcmp(List.arr[0], "activities")) {
                                    activities();
                                } 
                                else if (!strcmp(List.arr[0], "ping")) {
                                    ping(&List);
                                } 
                                else if (!strcmp(List.arr[0], "fg")) {
                                    fg_comm(List.arr);
                                } 
                                else if (!strcmp(List.arr[0], "bg")) {
                                    bg_comm(List.arr);
                                }
                                restore_redirection(&redir);
                            }
                            else {
                                execute(List.arr, background, home, history);
                            }
                        }

                        for (int i = 0; i < List.cnt; i++) {
                            free(List.arr[i]);
                        }
                        free(List.arr);
                    }

                    if (amp_ptr != NULL) {
                        ptr = amp_ptr + 1;
                    } else {
                        break;
                    }
                }
                segment = strtok_r(NULL, ";", &saveptr1);
            }
        }
        else {
            // EOF (Ctrl-D) detected
            printf("logout\n");
            // Kill all child processes
            for (int i = 0; i < process_count; i++) {
                if (shell_processes[i].status != 0) {
                    kill(shell_processes[i].pid, SIGKILL);
                }
            }
            
            cleanup_shell();
            free(history);
            exit(0);
        }
    }
    
    cleanup_shell();
    free(history);
    return 0;
}