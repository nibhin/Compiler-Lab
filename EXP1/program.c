#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
char keywords[][100]={"auto", "break", "case", "char", "const", "continue", "default", "do",
"double", "else", "enum", "extern", "float", "for", "goto", "if",
"int", "long", "register", "return", "short", "signed", "sizeof", "static",
"struct", "switch", "typedef", "union", "unsigned", "void", "volatile",
"while", "printf", "scanf", "fprintf", "FILE", "fopen", "exit", "sscanf",
"strcmp", "fclose", "strcpy", "fgetc", "EOF", "fgets"};
int kl=sizeof(keywords)/sizeof(keywords[0]);
int isKeyword(char word[]){
    for(int i=0;i<kl;i++){
        if(strcmp(word,keywords[i])==0){
            return 1;
        }
    }
    return 0;
}
int main(){
    char line[256],word[100];
    FILE *fp=fopen("sample.c","r");
    if(!fp){
        printf("Error in Opening File\n");
        return 1;
    }
    int linenumber=0;
    printf("Lexeme:\t%d\tToken\n",linenumber);
    while(fgets(line,sizeof(line),fp)){
        int i=0,j=0,inStr=0;
        while(line[i]){
            char ch=line[i];
            if(ch==' '||ch=='\t'||ch=='\n'||ch=='\r'){
                i++;
                continue;
            }
            if(ch=='"'){
                if(!inStr){
                    j=0;
                    inStr=1;
                }
                else{
                    word[j]='\0';
                    printf("%s\t%d\tString\n",word,linenumber);
                    inStr=0;
                }
                i++;
                continue;
            }
            if(inStr){
                word[j++]=ch;
                i++;
                continue;
            }
            if(ch=='#'){
                printf("#\t,%d\t,Preprocessor Directive\n",linenumber);
                break;
            }
            if(strchr("(){}[];,",ch)){
                i++;
                continue;
            }
            if(strchr("+-/*%=!<>&|",ch)){
                char op[3]={ch,'\0','\0'};
                char next=line[i+1];
                if ((ch == '<' && next == '=') || (ch == '>' && next == '=') || (ch == '=' && next == '=') || (ch == '!' && next == '=') || (ch == '&' && next == '&') || (ch == '|' && next == '|')){
                    op[1]=next;
                    i++;
                }
                printf("%s\t%d\tOperator\n",op,linenumber);
                i++;
                continue;
            }
            if (isdigit(ch)){
                j=0;
                while(isdigit(line[i])){
                    word[j++]=line[i++];
                }
                word[j]='\0';
                printf("%s\t%d\tDigit\n",word,linenumber);
                continue;
            }
            if (isalpha(ch)){
                j=0;
                while(isalpha(line[i])){
                    word[j++]=line[i++];
                }
                word[j]='\0';
                printf("%s\t%d\t%s\n",word,linenumber,isKeyword(word)?"KeyWord":"Identifier");
                continue;
            }
        }
        linenumber++;
    }
    fclose(fp);
    return 0;
}