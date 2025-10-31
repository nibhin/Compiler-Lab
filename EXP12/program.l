%{
#include<stdio.h>
int words=0,lines=0,chars=0;
FILE *yyin;
%}
%%
\n lines++;
[A-Za-z0-9]+ {words++;chars+=yyleng;}
. chars++;
%%
int main()
{
yyin=fopen("text.txt","r");
yylex();
fclose(yyin);
printf("lines= %d\nwords= %d\nCharacters= %d\n",lines,words,chars);
return 0;
}
int yywrap()
{
return 1;
}