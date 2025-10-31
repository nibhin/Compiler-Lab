#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

struct {
    char op[10],op1[10],op2[10],res[10];
    char flag;
} arr[20];

int n;

void change(int index, char res[]) {
    char *var_to_propagate = arr[index].res;
    for(int i = index + 1; i < n; i++) {
        if (strcmp(arr[i].res, var_to_propagate) == 0) {
            break;
        }
        if (strcmp(var_to_propagate, arr[i].op1) == 0) {
            strcpy(arr[i].op1, res);
        }
        if (strcmp(var_to_propagate, arr[i].op2) == 0) {
            strcpy(arr[i].op2, res);
        }
    }
}

void constant() {
    int result, op1, op2;
    char res[10];
    for (int i = 0; i < n; i++) {
        if (isdigit(arr[i].op1[0]) && isdigit(arr[i].op2[0]) || strcmp(arr[i].op, "=") == 0) {
            op1 = atoi(arr[i].op1);
            op2 = atoi(arr[i].op2);

            switch(arr[i].op[0]) {
                case '+': result = op1 + op2; break;
                case '-': result = op1 - op2; break;
                case '*': result = op1 * op2; break;
                case '/': result = op1 / op2; break;
                case '%': result = op1 % op2; break;
                case '=': result = op1;       break;
            }

            sprintf(arr[i].op, "=");
            sprintf(arr[i].op1, "%d", result);
            sprintf(arr[i].op2, "0");
            arr[i].flag = 1;

            sprintf(res, "%d", result);
            change(i, res);
        }
    }
}

int main() {
    printf("Enter no of intermediate code:");
    if (scanf("%d", &n) != 1) return 1;
    printf("Enter each line in format: <op> <op1> <op2> <res>\n");
    for(int i = 0; i < n; i++) {
        scanf("%s %s %s %s", arr[i].op, arr[i].op1, arr[i].op2, arr[i].res);
        arr[i].flag = 0;
    }

    constant();
    printf("\nOptimized code:\n");
    for(int i = 0; i < n; i++) {
        printf("%s %s %s %s\n", arr[i].op, arr[i].op1, arr[i].op2, arr[i].res);
    }
    return 0;
}