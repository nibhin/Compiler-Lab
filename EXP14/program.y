%{
#include <stdio.h>
int flag = 0;
%}

%token NUMBER
%left '+' '-'
%left '*' '/' '%'
%left '(' ')'

%%
ArithmeticExpression: E { printf("Output: %d\n", $$); return 0; };

E : E '+' E { $$ = $1 + $3; }
  | E '-' E { $$ = $1 - $3; }
  | E '*' E { $$ = $1 * $3; }
  | E '/' E { $$ = $1 / $3; }
  | E '%' E { $$ = $1 % $3; }
  | '(' E ')' { $$ = $2; }
  | NUMBER { $$ = $1; }
  ;

%%
int main() {
    printf("Enter the input:\n");
    yyparse();
    if (flag == 0)
        printf("Expression is Valid\n");
    return 0;
}

void yyerror() {
    printf("Expression is Invalid\n");
    flag = 1;
}
