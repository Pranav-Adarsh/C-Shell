#include "parser.h"

// Function to Split the Command into Tokens
splt Splitwise(char* str){
    int pos=0;
    splt List;
    List.cnt=0;
    List.pcnt=0;
    List.arr= malloc(256*sizeof(char*));
    char store[256]={0};
    int i=0;
    while(str[pos]!='\0' && str[pos]!=EOF){

        if(str[pos]==' ' || str[pos]=='\t' || str[pos]=='\r'){
            if(i>0){
                store[i]='\0';
                List.arr[List.cnt++]= strdup(store);
                i=0;
                store[0]='\0';
            }
            pos++;
            continue;
        }

        if(str[pos]=='>' && str[pos+1]=='>'){
            if (i>0) { 
                store[i]='\0';
                List.arr[List.cnt++] = strdup(store);
                i=0;
            }
            List.arr[List.cnt++] = strdup(">>");
            pos += 2;
            continue;
        }
        if(str[pos]=='&' && str[pos+1]=='&'){
            if (i>0){
                store[i] = '\0';
                List.arr[List.cnt++] = strdup(store);
                i=0;
            }
            List.arr[List.cnt++] = strdup("&&");
            pos += 2;
            continue;
        }
        if(str[pos]=='|' || str[pos]=='&' || str[pos]=='<' || str[pos]=='>' || str[pos]==';'){
            if(i>0){
                store[i]='\0';
                List.arr[List.cnt++]=strdup(store);
                i=0;
            }
            char op[2] = {str[pos], '\0'};
            List.arr[List.cnt++] = strdup(op);
            pos++;
            continue;
        }

        if(str[pos]=='\r'){
            pos++;
            continue;
        }
        if (i<255) { 
            store[i++] = str[pos++];
        } 
        else {
            pos++; 
        }

    }

    if(i>0){
        store[i]='\0';
        List.arr[List.cnt++]= strdup(store);
    }  

    List.arr[List.cnt] = NULL;
    return List;
}

bool symbol(char* str){
    if(!strcmp(str,"&"))return false;
    if(!strcmp(str,"|"))return false;
    if(!strcmp(str,">"))return false;
    if(!strcmp(str,"<"))return false;
    if(!strcmp(str,";"))return false;

    return true;
}

int atomic(splt* List){

    if(List->pcnt>=List->cnt || !symbol(List->arr[List->pcnt])){
        return 0;
    }

    if(!strcmp(List->arr[List->pcnt],"log"))containslog=1;
    List->pcnt++;

    while(1){
        if(List->pcnt>=List->cnt)break;
        
        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],"<")){
            List->pcnt++;
            if(List->pcnt<List->cnt && !symbol(List->arr[List->pcnt])){
                return 0;
            }
            List->pcnt++;
            continue;
        }

        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],">")){
            List->pcnt++;
            if(List->pcnt<List->cnt && !symbol(List->arr[List->pcnt])){
                return 0;
            }
            List->pcnt++;
            continue;
        }

         if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],">>")){
            List->pcnt++;
            if(List->pcnt>=List->cnt || !symbol(List->arr[List->pcnt])){
                return 0;
            }
            List->pcnt++;
            continue;
        }
        //*

        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],"|")){
            break;
        }
        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],"&")){
            break;
        }
        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],"&&")){
            break;
        }
        if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],";")){
            break;
        }

        if(List->pcnt<List->cnt && !symbol(List->arr[List->pcnt])){
            return 0;
        }

        List->pcnt++;

    }

    return 1;
}

int cmd_group(splt* List){
    if(!atomic(List))return 0;

    while(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],"|")){
        List->pcnt++;
        //printf("%d %d\n",List->pcnt,List->cnt);
        if(List->pcnt==List->cnt)return 0;
        if(!atomic(List))return 0;
    }

    return 1;
}

int shell_cmd(splt* List){
    if(!cmd_group(List))return 0;

    while(List->pcnt<List->cnt && (!strcmp(List->arr[List->pcnt],"&") || !strcmp(List->arr[List->pcnt],"&&"))){
        if(!strcmp(List->arr[List->pcnt],"&&")){
            List->pcnt++;
            if(List->pcnt==List->cnt)return 0;
        }
        else{
            List->pcnt++;
            if(List->pcnt==List->cnt)return 1;
        }
        if(!cmd_group(List))return 0;
    }

    if(List->pcnt<List->cnt && !strcmp(List->arr[List->pcnt],";")){
        List->pcnt++;
        if(List->pcnt==List->cnt)return 0;
        if(!shell_cmd(List))return 0;
    }

    return 1;
}