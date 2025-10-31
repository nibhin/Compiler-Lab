#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
char s[100],stack[100],post[100],queue[100];
int top=-1,j=0,front=-1;
int precedence(char c){
    switch(c){
        case '+':return 1;
        case '-':return 1;
        case '*':return 2;
        case '/':return 2;
        case '^':return 3;
        default:return 0;
    }
}
void postfix(){
    int n=strlen(s),i=0;
    while(s[i]!='\0'){
        if(s[i]=='(')
            stack[++top]=s[i];
        else if(isalnum(s[i]))
            post[j++]=s[i];
        else if (precedence(s[i])){
            if(precedence(stack[top])>=precedence(s[i])){
                post[j++]=stack[top--];
            }
            stack[++top]=s[i];
        }
        else if(s[i]==')'){
            while(stack[top]=='('){
                post[j++]=stack[top--];
            }
            top--;
        }
        i++;
    }
    while(top!=-1)
        post[j++]=stack[top--];
    post[j]='\0';
}
int main(){
    int i=0;
    char ind='1';
    printf("Enter Expression : \n");
    scanf("%s",s);
    postfix();
    FILE *t=fopen("3ac.txt","w");
    FILE *q=fopen("quadruple.txt","w");
    FILE *tr=fopen("triple.txt","w");
    printf("Infix : %s\tPostfix : %s\n",s,post);
    while(post[i]!='\0'){
        if(precedence(post[i])){
            char a=queue[front--];
            char b=queue[front--];
            if(isdigit(a) && isdigit(b)){
                fprintf(t,"t%c = t%c %c t%c\n",ind,b,post[i],a);
                fprintf(q,"%c\tt%c\tt%c\tt%c\n",post[i],b,a,ind);
            }
            else if(isdigit(b)){
                fprintf(t,"t%c = t%c %c %c\n",ind,b,post[i],a);
                fprintf(q,"%c\tt%c\t%c\tt%c\n",post[i],b,a,ind);
            }
            else if(isdigit(a)){
                fprintf(t,"t%c = %c %c t%c\n",ind,b,post[i],a);
                fprintf(q,"%c\t%c\tt%c\tt%c\n",post[i],b,a,ind);
            }
            else{
                fprintf(t,"t%c = %c %c %c\n",ind,b,post[i],a);
                fprintf(q,"%c\t%c\t%c\tt%c\n",post[i],b,a,ind);
            }
            fprintf(tr,"%c\t%c\t%c\t%c\n",ind,post[i],b,a);
            front++;
            queue[front]=ind;
            ind++;
        }
        else
            queue[++front]=post[i];
        i++;
    }
}