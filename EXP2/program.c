#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
char stack[50],input[50];
int i=0,top=0;
char precedence[8][8]={/*  +   -   *   /   i   (   )   $  */
            /* + */     {'>','>','<','<','<','<','>','>'},
            /* - */     {'>','>','<','<','<','<','>','>'},
            /* * */     {'>','>','>','>','<','<','>','>'},
            /* / */     {'>','>','>','>','<','<','>','>'},
            /* i */     {'>','>','>','>','e','e','>','>'},
            /* ( */     {'<','<','<','<','<','<','=','e'},
            /* ) */     {'>','>','>','>','e','e','>','>'},
            /* $ */     {'<','<','<','<','<','<','<','a'}};
char handles[][6]={"E+E","E-E","E*E","E/E","(E)","i"};
int getindex(char c){
    switch(c){
        case '+':return 0;
        case '-':return 1;
        case '*':return 2;
        case '/':return 3;
        case 'i':return 4;
        case '(':return 5;
        case ')':return 6;
        case '$':return 7;
        default:return -1;
    }
}
int findTopTerminal(){
    for(int k=top;k>=0;k--){
        if(getindex(stack[k])!=-1)
            return k;
    }
    return -1;
}
int reduce(){
    for(int h=0;h<6;h++){
        int len=strlen(handles[h]);
        if(top+1>=len){
            int matched=1;
            for(int j=0;j<len;j++){
                if(stack[top-len+j+1]!=handles[h][j])
                    matched=0;
            }
            if(matched){
                top=top-len+1;
                stack[top]='E';
                stack[top+1]='\0';
                printf("Reduced E -> %s\n",handles[h]);
                return 1;
            }
        }
    }
    return 0;
}
int main(){
    char raw[10];
    int j=0;
    printf("Enter Expression\n");
    scanf("%s",raw);
    for(int k=0;raw[k];k++){
        if (isalnum(raw[k]))
            input[j++]='i';
        else
            input[j++]=raw[k];
    }
    input[j++]='$';
    input[j]='\0';
    strcpy(stack,"$");
    top=0;
    printf("\nStack\t\tInput\t\tAction\n");
    while(1){
        int pos=findTopTerminal();
        char a=stack[pos];
        char b=input[i];
        if(a=='$' && b=='$')
            break;
        int row=getindex(a);
        int col=getindex(b);
        if(row==-1 ||col==-1){
            printf("Invalid Expression\n");
            return 0;
        }
        char relation=precedence[row][col];
        if(relation=='<' || relation=='='){
            stack[++top]=input[i++];
            stack[top+1]='\0';
            printf("%s\t\t%s\t\tShift\n",stack,input+i);
        }
        else if(relation=='>'){
            int reduced=0;
            while(reduce()){
                reduced =1;
                printf("%s\t\t%s\n",stack,input+i);
            }
            if(!reduced){
                printf("Invalid Expression\n");
                return 0;
            }
        }
        else{
            printf("Invalid precedence\n");
            return 0;
        }
    }
    if(strcmp(stack,"$E")==0 && input[i]=='$'){
        printf("Expression Accepted\n");
        return 0;
    }
    else{
        printf("Expression Not Accepted\n");
        return 0;
    }
}