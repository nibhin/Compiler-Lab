#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
int n,sc,t,transitions[20][20][20],closure[20];
char symbol[10];
int getindex(char c){
    for(int i=0;i<sc;i++){
        if(symbol[i]==c){
            return i+1;
        }
    }
    return -1;
}
void findclosure(int state,int closure[]){
    if(closure[state])return;
    closure[state]=1;
    for(int i=0;i<n;i++){
        if(transitions[state][0][i])
            findclosure(i,closure);
    }
}
void printclosure(){
    printf("\nEpsion Closures Table\n");
    printf("State\t|Epsilon Closure\n");
    printf("--------------------------------\n");
    for(int i=0;i<n;i++){
        int closure[20]={0};
        printf(" %c \t={",'A'+i);
        findclosure(i,closure);
        int first=1;
        for(int k=0;k<n;k++){
            if(closure[k]){
                if(!first)
                    printf(", ");
                printf(" %c ",'A'+k);
                first=0;
            }
        }
        printf("}\n");
    }
}
int main(){

    printf("Enter number of States\n");
    scanf("%d",&n);
    printf("Enter number of input Symbols\n");
    scanf("%d",&sc);
    printf("Enter Symbols\n");
    for(int i=0;i<sc;i++){
        scanf(" %c",&symbol[i]);
    }
    printf("Enter number of transitions\n");
    scanf("%d",&t);
    for(int i=0;i<n;i++){
        for(int j=0;j<sc;j++){
            for(int k=0;k<n;k++){
                transitions[i][j][k]=0;
            }
        }
    }
    printf("Enter Transitions\n");
    for(int i=0;i<t;i++){
        char from,to,sym;
        scanf(" %c %c %c",&from,&sym,&to);
        int f_idx=from-'A';
        int t_idx=to-'A';
        int s_idx=(sym=='e')?0:getindex(sym);
        transitions[f_idx][s_idx][t_idx]=1;
    }
    printclosure();
    return 0;
}