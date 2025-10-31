#include<stdio.h>
void main(){
    int num1,num2;
    printf("Enter 2 numbers\n");
    scanf("%d%d",&num1,num2);
    int sum=num1+num2;
    if(sum%2!=0){
        printf("Sum is Odd\n");
    }
    else{
        printf("Sum is Even\n");
    }
}