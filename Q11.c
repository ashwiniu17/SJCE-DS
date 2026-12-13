
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

struct Stack
{
    int top;
    char s[MAX];
};

struct EvalStack
{
    int top;
    int s[MAX];
};

void push(struct Stack *st, char x)
{
    st->s[++st->top] = x;
}

char pop(struct Stack *st)
{
    return st->s[st->top--];
}

void pushEval(struct EvalStack *st, int x)
{
    st->s[++st->top] = x;
}

int popEval(struct EvalStack *st)
{
    return st->s[st->top--];
}

int priority(char x)
{
    if (x == '^')
        return 3;
    if (x == '*' || x == '/')
        return 2;
    if (x == '+' || x == '-')
        return 1;
    return 0;
}

void reverse(char s[])
{
    int i, j;
    char temp;

    for (i = 0, j = strlen(s) - 1; i < j; i++, j--)
    {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }
}

void infixToPrefix(char infix[], char prefix[])
{
    struct Stack st;
    char rev[MAX], post[MAX];
    int i, k = 0;

    st.top = -1;

    strcpy(rev, infix);
    reverse(rev);

    for (i = 0; rev[i] != '\0'; i++)
    {
        if (rev[i] == '(')
            rev[i] = ')';
        else if (rev[i] == ')')
            rev[i] = '(';
    }

    for (i = 0; rev[i] != '\0'; i++)
    {
        char ch = rev[i];

        if (isalnum(ch))
            post[k++] = ch;

        else if (ch == '(')
            push(&st, ch);

        else if (ch == ')')
        {
            while (st.top != -1 && st.s[st.top] != '(')
                post[k++] = pop(&st);

            if (st.top != -1)
                pop(&st);
        }
        else
        {
            while (st.top != -1 && st.s[st.top] != '(' &&
                   (priority(st.s[st.top]) > priority(ch) ||
                   (priority(st.s[st.top]) == priority(ch) && ch == '^')))
                post[k++] = pop(&st);

            push(&st, ch);
        }
    }

    while (st.top != -1)
        post[k++] = pop(&st);

    post[k] = '\0';

    strcpy(prefix, post);
    reverse(prefix);
}

int evaluatePrefix(char prefix[])
{
    struct EvalStack st;
    int i, a, b;

    st.top = -1;

    for (i = strlen(prefix) - 1; i >= 0; i--)
    {
        char ch = prefix[i];

        if (isdigit(ch))
            pushEval(&st, ch - '0');

        else
        {
            a = popEval(&st);
            b = popEval(&st);

            switch (ch)
            {
                case '+': pushEval(&st, a + b); break;
                case '-': pushEval(&st, a - b); break;
                case '*': pushEval(&st, a * b); break;
                case '/': pushEval(&st, a / b); break;
                case '^': pushEval(&st, (int)pow(a, b)); break;
            }
        }
    }

    return popEval(&st);
}

int main()
{
    char infix[MAX], prefix[MAX];
    int choice;

    do
    {
        printf("\n1. Convert Infix to Prefix and Evaluate");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter infix expression: ");
            scanf("%s", infix);

            infixToPrefix(infix, prefix);

            printf("Prefix expression: %s", prefix);
            printf("\nResult: %d\n", evaluatePrefix(prefix));
        }

    } while (choice != 0);

    return 0;
}
