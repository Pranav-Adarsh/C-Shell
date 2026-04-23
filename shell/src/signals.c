#include "signals.h"


void sigtstp_handler(int sig) {
    if (fg_pgid!=0 && fg_command!=NULL) {
        // Send SIGTSTP to foreground process group
        kill(-fg_pgid, SIGTSTP);
        
        // Add to background processes with "Stopped" status
        if (job_count<100) {
            background_jobs[job_count].pid = fg_pgid;
            background_jobs[job_count].command = strdup(fg_command);
            background_jobs[job_count].completed = false;
            
            printf("\n[%d] Stopped %s\n", next_job_number, fg_command);
            
            job_count++;
            next_job_number++;
        }
        
        // Also update activities tracking
        if (process_count<100) {
            shell_processes[process_count].pid=fg_pgid;
            shell_processes[process_count].command=strdup(fg_command);
            shell_processes[process_count].status=2;
            process_count++;
        }
        
        fg_pgid = 0;
        free(fg_command);
        fg_command = NULL;
    }
    return;
}

void sigint_handler(int sig) {
    if (fg_pgid != 0) {
        // Send SIGINT to foreground process group
        kill(-fg_pgid, SIGINT);
        printf("\n"); // Print newline after ^C
    }
    return;
}

void setup_signal_handlers() {
    struct sigaction sa;
    // Ctrl-C (SIGINT) handler
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);
    
    // Ctrl-Z (SIGTSTP) handler  
    sa.sa_handler = sigtstp_handler;
    sigaction(SIGTSTP, &sa, NULL);
    
    // Ignore SIGTTOU and SIGTTIN to avoid shell stopping
    signal(SIGTTOU, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
}
