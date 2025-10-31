#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#define MAX 50
#define EPSILON '#'
char productions[MAX][MAX];
int p_count=0,nt_count=0;
char non_terminals[MAX];
char FIRST[MAX][MAX],FOLLOW[MAX][MAX];
int is_non_terminal(char c){
    return c>='A' &&c<='Z';
}
int get_nt_index(char c){
    for(int i=0;i<nt_count;i++){
        if(non_terminals[i]==c)
            return i;
    }
    return -1;
}
void add_to_set(char set[],char c){
    if(strchr(set,c)==NULL){
        int len=strlen(set);
        set[len]=c;
        set[len+1]='\0';
    }
}
void calculate_first(char c){
    int idx=get_nt_index(c);
    for(int i=0;i<p_count;i++){
        if(productions[i][0]!=c)
            continue;
        int j=3;
        char symbol=productions[i][j];
        if(!symbol)
            continue;
        if(!is_non_terminal(symbol))
            add_to_set(FIRST[idx],symbol);
        else{
            for(int k=j;productions[i][k];k++){
                char s=productions[i][k];
                if(!is_non_terminal(s)){
                    add_to_set(FIRST[idx],s);
                    break;
                }
                else{
                    int s_idx=get_nt_index(s);
                    calculate_first(s);
                    int has_eps=0;
                    for(int m=0;m<strlen(FIRST[s_idx]);m++){
                        if(FIRST[s_idx][m]==EPSILON)
                            has_eps=1;
                        else
                            add_to_set(FIRST[idx],FIRST[s_idx][m]);
                    }
                    if(!has_eps)
                        break;
                    if(!productions[i][k+1])
                        add_to_set(FIRST[idx],EPSILON);
                }
            }
        }
    }
}
void calculate_follow(){
    add_to_set(FOLLOW[0],'$');
    int changed;
    do{
        changed=0;
        for(int i=0;i<p_count;i++){
            int lhs_idx=get_nt_index(productions[i][0]);
            for(int j=3;productions[i][j];j++){
                char B=productions[i][j];
                if(!is_non_terminal(B))
                    continue;
                int B_idx=get_nt_index(B);
                int k=j+1;
                int epsilon_flag=0;
                for(;productions[i][k];k++){
                    char next=productions[i][k];
                    if(!is_non_terminal(next)){
                        int len_before=strlen(FOLLOW[B_idx]);
                        add_to_set(FOLLOW[B_idx],next);
                        if(len_before<strlen(FOLLOW[B_idx]))
                            changed=1;
                        epsilon_flag=0;
                        break;
                    }
                    else{
                        int next_idx=get_nt_index(next);
                        int eps=0;
                        for(int m=0;m<strlen(FIRST[next_idx]);m++){
                            if(FIRST[next_idx][m]==EPSILON)
                                eps=1;
                            else
                                add_to_set(FOLLOW[B_idx],FIRST[next_idx][m]);
                        }
                        if(!eps){
                            epsilon_flag=0;
                            break;
                        }
                        else
                            epsilon_flag=1;
                    }
                }
                if(!productions[i][k] || epsilon_flag){
                    int len_before=strlen(FOLLOW[B_idx]);
                    for(int m=0;m<strlen(FOLLOW[lhs_idx]);m++)
                        add_to_set(FOLLOW[B_idx],FOLLOW[lhs_idx][m]);
                    if(strlen(FOLLOW[B_idx])>len_before)
                        changed=1;
                }
            }
        }
    }while(changed);
}
void print_set(char set[]){
    printf("{ ");
    for(int i=0;set[i];i++){
        printf("%c",set[i]);
        if(i<strlen(set)-1)
            printf(", ");
    }
    printf("}");
}
int main(){
    printf("Enter number of productions\n");
    scanf("%d",&p_count);
    printf("Enter productions\n");
    for(int i=0;i<p_count;i++){
        scanf("%s",productions[i]);
        char c=productions[i][0];
        if (get_nt_index(c)==-1){
            non_terminals[nt_count++]=c;
        }
    }
    for(int i=0;i<nt_count;i++)
        calculate_first(non_terminals[i]);
    calculate_follow();
    printf("\nFIRST SETS:\n");
    for(int i=0;i<nt_count;i++){
        printf("FIRST of %c\t: ",non_terminals[i]);
        print_set(FIRST[i]);
        printf("\n");
    }
    printf("\nFOLLOW SETS:\n");
    for(int i=0;i<nt_count;i++){
        printf("FOLLOW of %c\t: ",non_terminals[i]);
        print_set(FOLLOW[i]);
        printf("\n");
    }
    return 0;
}