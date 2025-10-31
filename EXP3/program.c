#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
char input[10];
int i=0,err=0;
void E();
void Eprime();
void T();
void Tprime();
void F();
void F(){
    if (isalnum(input[i]))
        i++;
    else if(input[i]=='('){
        i++;
        E();
        if(input[i]==')')
            i++;
        else
            err=1;//paranthesis
    }
    else if ((input[i]=='+') || (input[i]=='-') || (input[i]=='*') || (input[i]=='/')){
			err=2;//operator	
	}
	else{
		err=3;
	}
}
void TPrime(){
    if(input[i]=='*' ||input[i]=='/'){
        i++;
        F();
        TPrime();
    }
	else if ((input[i]=='^') || (input[i]=='%'))
        err=4;//operator
}
void EPrime(){
    if(input[i]=='+' ||input[i]=='-'){
        i++;
        T();
        EPrime();
    }
	else if ((input[i]=='^') || (input[i]=='%'))
        err=4;//operator
}
void T(){
    F();
    TPrime();
}
void E(){
    T();
    EPrime();
}
int main(){
    printf("Enter Expression\n");
    scanf("%s",input);
    E();
    if (strlen(input)==i && err==0){
		printf("%s is accepted \n",input);
	}
	else if (err==1){
		printf("%s is not accepted \n",input);
		printf("Missing Paranthesis ')'\n");
	}
	else if (err==2){
		printf("%s is not accepted \n",input);
		printf("Invalid Operator\n");
	}
	else if (err==3){
		printf("%s is not accepted \n",input);
		printf("Missing operand / Not Possible to parse\n");
	}
	else if (err==4){
		printf("%s is not accepted \n",input);
		printf("Invalid Operator\n");
	}
	else{
		printf("Invalid Expression\n");
	}
	return 0;
}