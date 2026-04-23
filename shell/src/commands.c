#include "commands.h"
#include "utils.h"
#include "execute.h"

// HOP COMMAND FUNCTION
void hop(splt* List, char* home){

    char currwd[PATH_MAX];
    if(!getcwd(currwd, sizeof(currwd))){
        perror("getcwd");
        return;
    }

    if(List->cnt==1){
        List->arr[1]= strdup("~");
        List->cnt++;
    }

    for(int i=1;i<List->cnt;i++){
        char* curr= List->arr[i];

        if(!strcmp(curr,"~")){  //HOME DIRECTORY
            if(chdir(home)!=0){
                perror("chdir");
            }

            strcpy(pwd,currwd);
        }
        else if(!strcmp(curr,".")){ //DO NOTHING
            //nothing 
        }
        else if(!strcmp(curr,"..")){ //GO TO PARENT DIRECTORY
            if(chdir("..")!=0){
                perror("chdir");
            }

            strcpy(pwd,currwd);
        }
        else if(!strcmp(curr,"-")){ //GO TO PREV DIRECTORY
           if(!strcmp(pwd,"")){
                //DO NOTHING
           }

           else{
                if(chdir(pwd)!=0){
                    perror("chdir");
                }
                strcpy(pwd,currwd);
           }
        }
        else{
            if(chdir(curr)!=0){
                printf("No such directory!\n");
            }
            strcpy(pwd,currwd);
        }

        if(!getcwd(currwd, sizeof(currwd))){
            perror("getcwd");
            return;
        }
    
    }
    return;
}

void lflag(const char *path) {
    DIR *d;
    struct dirent *dir;
    d = opendir(path);
    if(d==NULL) {
        perror("opendir");
        return;
    }

    char* storage[1024];
    int i=0;

    while ((dir = readdir(d)) != NULL) {
        if (dir->d_name[0] == '.') continue;
            storage[i++]= strdup(dir->d_name);
        }
    closedir(d);

    qsort(storage, i, sizeof(char *), cmpfunc);

    for (int j = 0; j < i; j++) {
        printf("%s\n", storage[j]);
        free(storage[j]);
    }
    
}

void aflag(const char *path) {
    DIR *d;
    struct dirent *dir;
    d = opendir(path);
    if(d==NULL) {
        perror("opendir");
        return;
    }

    char* storage[1024];
    int i=0;

    while ((dir = readdir(d)) != NULL) {
            storage[i++]= strdup(dir->d_name);
        }
    closedir(d);

    qsort(storage, i, sizeof(char *), cmpfunc);

    for (int j = 0; j < i; j++) {
        printf("%s ", storage[j]);
        free(storage[j]);
    }
    printf("\n");
}

void alflag(const char *path) {
    DIR *d;
    struct dirent *dir;
    d = opendir(path);
    if(d==NULL) {
        perror("opendir");
        // printf("\n%s\n",path);
        return;
    }

    char* storage[1024];
    int i=0;

    while ((dir = readdir(d)) != NULL) {
            storage[i++]= strdup(dir->d_name);
        }
    closedir(d);

    qsort(storage, i, sizeof(char *), cmpfunc);

    for (int j = 0; j < i; j++) {
        printf("%s\n", storage[j]);
        free(storage[j]);
    }

}

void noflag(const char *path) {
    DIR *d;
    struct dirent *dir;
    d = opendir(path);
    if(d==NULL) {
        perror("opendir");
        return;
    }

    char* storage[1024];
    int i=0;

    while ((dir = readdir(d)) != NULL) {
        if (dir->d_name[0] == '.') continue;
            storage[i++]= strdup(dir->d_name);
        }
    closedir(d);

    qsort(storage, i, sizeof(char *), cmpfunc);

    for (int j = 0; j < i; j++) {
        printf("%s ", storage[j]);
        free(storage[j]);
    }
    printf("\n");
}

//REVEAL COMMAND FUNCTION
void reveal(splt* List, char* home){
    
    //  if(List->cnt==1){
    //     List->arr[1]= strdup("~");
    //     List->cnt++;
    // }

    int flag_a=0;
    int flag_l=0;
    int last=0;     //handling no args
    int arg=0;

    for(int i=1;i<List->cnt;i++){
        char* curr= List->arr[i];

        if(strchr(curr,'a')!=NULL && curr[0]=='-'){
            flag_a=1;
            if(i==List->cnt-1){
                last=1;
            }
        }
        if(strchr(curr,'l')!=NULL && curr[0]=='-'){
            flag_l=1;
             if(i==List->cnt-1){
                last=1;   
            }
        }

        if((!strcmp(curr,"~")) || last==1){  //HOME DIRECTORY
            // printf("%s\n",home);
            arg++;
            if(arg>1){
                printf("reveal: Invalid Syntax!\n");
                return;
            }
            if(flag_a==1 && flag_l==1){
                alflag(home);
            }
            else if(flag_a==1){
                aflag(home);
            }
            else if(flag_l==1){
                lflag(home);
            }
            else{
                noflag(home);
            }
        }
        else if(!strcmp(curr,".")){ //DO NOTHING
            //nothing 
            arg++;
            if(arg>1){
                printf("reveal: Invalid Syntax!\n");
                return;
            }
        }
        else if(!strcmp(curr,"..")){ //GO TO PARENT DIRECTORY
            arg++;
            if(arg>1){
                printf("reveal: Invalid Syntax!\n");
                return;
            }

            if(flag_a==1 && flag_l==1){
                alflag("..");
            }
            else if(flag_a==1){
                aflag("..");
            }
            else if(flag_l==1){
                lflag("..");
            }
            else{
                noflag("..");
            }
        }
        else if(!strcmp(curr,"-")){ //GO TO PREV DIRECTORY
            arg++;

            if(arg>1){
                printf("reveal: Invalid Syntax!\n");
                return;
            }

            if(strlen(pwd)==0){
                printf("No such directory!\n");
                continue;
            }
            if(flag_a==1 && flag_l==1){
                alflag(pwd);
            }
            else if(flag_a==1){
                aflag(pwd);
            }
            else if(flag_l==1){
                lflag(pwd);
            }
            else{
                noflag(pwd);
            }
    
        }
        else if(curr[0]!='-'){
            arg++;
            if(arg>1 || (i+1<List->cnt && List->arr[i+1][0]!='-')){
                printf("reveal: Invalid Syntax!\n");
                return;
            }

            DIR *d;
            //struct dirent *dir;
            d = opendir(curr);
            if(d==NULL) {
                printf("No such directory!\n");
                return;
            }
            closedir(d);

            if(flag_a==1 && flag_l==1){
                alflag(curr);
            }
            else if(flag_a==1){
                aflag(curr);
            }
            else if(flag_l==1){
                lflag(curr);
            }
            else{
                noflag(curr);
            }
        }

    }
    
    if(arg==0){
        char currwd[PATH_MAX];
        if(!getcwd(currwd, sizeof(currwd))){
            perror("getcwd");
            return;
        }
        if(flag_a==1 && flag_l==1){
            alflag(currwd);
        }
        else if(flag_a==1){
            aflag(currwd);
        }
        else if(flag_l==1){
            lflag(currwd);
        }
        else{
            noflag(currwd);
        }
    }

    return;
}

//LOG COMMAND FUNCTION
void logi(splt* List, char* home,char* history){

    if(List->cnt==1){
        for(int i=0;i<size;i++){
            printf("%s\n",theLOG[(point+i)%15]);
        }
        return;
    }

    else if(!strcmp(List->arr[1],"purge")){
        size=0;
        point=0;
        for (int i = 0; i < 15; i++) {
            if (theLOG[i]) {
                free(theLOG[i]);
                theLOG[i] = NULL;
            }
        }
        fclose(fopen(history, "w"));
        return;
    }

    else if(!strcmp(List->arr[1],"execute")){

        if(List->arr[2]==NULL){
            fprintf(stderr, "log:Invalid Syntax!\n");
        }

        int ind = atoi(List->arr[2]);
        if(ind<=0 || ind>size){printf("Invalid Index!\n"); return;}
        int dex = (point + size - ind )%15;
        
        splt hlist= Splitwise(theLOG[dex]);
        // if(!strcmp(hlist.arr[0],"reveal"))reveal(&hlist,home);
        // else if(!strcmp(hlist.arr[0],"hop"))hop(&hlist,home);
        // else
        // execute(hlist.arr, false,home,history);
        // return;

        bool background = false;
        if (hlist.cnt > 0 && !strcmp(hlist.arr[hlist.cnt - 1], "&")) {
            background = true;
            free(hlist.arr[hlist.cnt - 1]);
            hlist.arr[hlist.cnt - 1] = NULL;
            hlist.cnt--;
        }

        bool has_pipe = false;
        for (int i = 0; i < hlist.cnt; i++) {
            if (strcmp(hlist.arr[i], "|") == 0) {
                has_pipe = true;
                break;
            }
        }

        if(has_pipe){
            execute_pipeline(hlist.arr,hlist.cnt, background, home, history);
        }
        else if (is_builtin_command(hlist.arr[0])) {
            RedirectionInfo redir = handle_redirection(hlist.arr, &hlist.cnt);
            
            if (!strcmp(hlist.arr[0], "hop")) {
                hop(&hlist, home);
            }
            else if (!strcmp(hlist.arr[0], "reveal")) {
                reveal(&hlist, home);
            }
            else if (!strcmp(hlist.arr[0], "log")) {
                logi(&hlist, home, history);
            }
            else if (!strcmp(hlist.arr[0], "activities")) {
                activities();
            }
            else if (!strcmp(hlist.arr[0], "ping")) {
                ping(&hlist);
            }
            else if (!strcmp(hlist.arr[0], "fg")) {
                fg_comm(hlist.arr);
            }
            else if (!strcmp(hlist.arr[0], "bg")) {
                bg_comm(hlist.arr);
            }
            restore_redirection(&redir);
        }
        else{
            execute(hlist.arr,background,home,history);
        }
    }

    else{
        fprintf(stderr, "log:Invalid Syntax!\n");
    }
    
    return;
}

void activities(){
    check_process_states();
    
    if (process_count == 0) {
        printf("No active processes\n");
        return;
    }
    
    int indices[process_count];
    for (int i=0; i<process_count;i++) {
        indices[i] = i;
    }
    
    for (int i=0; i<process_count-1;i++) {
        for (int j=i+1; j<process_count;j++) {
            if (strcmp(shell_processes[indices[i]].command, shell_processes[indices[j]].command)>0){
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
        }
    }
    
    for (int i=0;i<process_count;i++) {
        int idx = indices[i];
        const char* state = shell_processes[idx].status==2 ? "Stopped" : "Running";
        printf("[%d] : %s - %s\n", shell_processes[idx].pid, shell_processes[idx].command,state);
    }

    return;
}

void ping(splt* List){
    
    if(List->cnt!=3){
        printf("Invalid Syntax!\n");
        return;
    }

    char* ptr;
    pid_t pid= (pid_t)strtol(List->arr[1],&ptr,10);
    if(*ptr!='\0') {
        printf("Invalid syntax!\n");
        return;
    }
    
    int signal= (int)strtol(List->arr[2],&ptr,10);
    if(*ptr!='\0') {
        printf("Invalid syntax!\n");
        return;
    }

    int finalsig= signal%32;
    if(finalsig<0)finalsig+=32;

    if(kill(pid, finalsig)==0){
        printf("Sent signal %d to process with pid %d\n", signal, pid);
    } 
    else{
        if(errno==ESRCH){
            printf("No such process found\n");
        }
        else if(errno=EINVAL){
            printf("Invalid syntax!\n");
        }
    }

    return;
}

void fg_comm(char** args) {
    BackgroundJob* job_to_fg = NULL;

    if (args[1] == NULL) {
        job_to_fg = get_most_recent_active_job();
    } else {
        int job_num = atoi(args[1]);
        job_to_fg = find_job_by_job_num(job_num);
    }

    if (job_to_fg == NULL) {
        fprintf(stderr, "No such job\n");
        return;
    }

    pid_t job_pgid = job_to_fg->pid; 
    ShellProcess* proc_status = find_process_status_by_pid(job_pgid);

    printf("%s\n", job_to_fg->command);

    tcsetpgrp(STDIN_FILENO, job_pgid);

    if (proc_status && proc_status->status == 2) { 
        if (kill(-job_pgid, SIGCONT) < 0) {
            perror("kill (SIGCONT)");
        }
    }

    job_to_fg->completed = true; 

    fg_pgid = job_pgid;
    if (fg_command) free(fg_command);
    fg_command = strdup(job_to_fg->command);

    int status;
    waitpid(job_pgid, &status, WUNTRACED);

    tcsetpgrp(STDIN_FILENO, getpgid(0)); 

    fg_pgid = 0;
    free(fg_command);
    fg_command = NULL;

    if (WIFEXITED(status) || WIFSIGNALED(status)) {
        for (int i = 0; i < process_count; i++) {
            if (shell_processes[i].pid == job_pgid) {
                shell_processes[i].status = 0;
                break;
            }
        }
        for (int i = 0; i < job_count; i++) {
             if (background_jobs[i].pid == job_pgid) {
                 background_jobs[i].completed = true;
                 break;
             }
        }
    } 
    else if (WIFSTOPPED(status)) {
        char* cmd = job_to_fg->command; 

        for (int i = 0; i < process_count; i++) {
            if (shell_processes[i].pid == job_pgid) {
                shell_processes[i].status = 2; 
                if (shell_processes[i].command) free(shell_processes[i].command);
                shell_processes[i].command = strdup(cmd); 
                break;
            }
        }

        if (job_count < 100) {
            background_jobs[job_count].pid = job_pgid;
            background_jobs[job_count].command = strdup(cmd); 
            background_jobs[job_count].job_number = next_job_number;
            background_jobs[job_count].completed = false;
            
            printf("\n[%d] Stopped %s\n", next_job_number, cmd);
            
            job_count++;
            next_job_number++;
        }
    }

}

void bg_comm(char** args) {
    BackgroundJob* job_to_bg = NULL;

    if (args[1] == NULL) {
        job_to_bg = get_most_recent_active_job();
    } else {
        int job_num = atoi(args[1]);
        job_to_bg = find_job_by_job_num(job_num);
    }

    if (job_to_bg == NULL) {
        fprintf(stderr, "No such job\n");
        return;
    }

    pid_t job_pgid = job_to_bg->pid;
    ShellProcess* proc_status = find_process_status_by_pid(job_pgid);

    if (proc_status && proc_status->status == 1) { // 1 == Running
        fprintf(stderr, "Job already running\n");
        return;
    }

    if (proc_status && proc_status->status == 2) { // 2 == Stopped
        
        if (kill(-job_pgid, SIGCONT) < 0) {
            perror("kill (SIGCONT)");
        }

        proc_status->status = 1;

        printf("[%d] %s &\n", job_to_bg->job_number, job_to_bg->command);

        char* new_cmd_str = malloc(strlen(job_to_bg->command) + 4); 
        sprintf(new_cmd_str, "%s &", job_to_bg->command);
        
        free(job_to_bg->command);
        job_to_bg->command = new_cmd_str;

        free(proc_status->command);
        proc_status->command = strdup(new_cmd_str);

    } else {
         fprintf(stderr, "No such job\n");
    }
}