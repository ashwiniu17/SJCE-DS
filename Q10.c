
#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 50

// Stack structure
struct Stack
{
    int top;
    char s[MAX];
};

// Evaluation stack
struct EvalStack
{
    int top;
    int s[MAX];
};

// Push character
void push(struct Stack *st, char ch)
{
    st->s[++st->top] = ch;
}

// Pop character
char pop(struct Stack *st)
{
    return st->s[st->top--];
}

// Push integer
void pushEval(struct EvalStack *st, int x)
{
    st->s[++st->top] = x;
}

// Pop integer
int popEval(struct EvalStack *st)
{
    return st->s[st->top--];
}

// Operator precedence
int precedence(char ch)
{
    switch(ch)
    {
        case '+':
        case '-': return 1;

        case '*':
        case '/': return 2;

        case '^': return 3;
    }

    return 0;
}

// Infix to postfix conversion
void infixToPostfix(char infix[], char postfix[])
{
    struct Stack st;
    int i, j = 0;
    char ch;

    st.top = -1;

    for(i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if(isalnum((unsigned char)ch))
            postfix[j++] = ch;

        else if(ch == '(')
            push(&st, ch);

        else if(ch == ')')
        {
            while(st.top != -1 && st.s[st.top] != '(')
                postfix[j++] = pop(&st);

            if(st.top != -1)
                pop(&st);
        }

        else
        {
            while(st.top != -1 &&
                  st.s[st.top] != '(' &&
                  precedence(st.s[st.top]) >= precedence(ch))
            {
                postfix[j++] = pop(&st);
            }

            push(&st, ch);
        }
    }

    while(st.top != -1)
        postfix[j++] = pop(&st);

    postfix[j] = '\0';
}

// Postfix evaluation
int evaluatePostfix(char postfix[])
{
    struct EvalStack st;
    int i, a, b;
    char ch;

    st.top = -1;

    for(i = 0; postfix[i] != '\0'; i++)
    {
        ch = postfix[i];

        if(isdigit((unsigned char)ch))
            pushEval(&st, ch - '0');

        else
        {
            b = popEval(&st);
            a = popEval(&st);

            switch(ch)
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

// Main function
int main()
{
    char infix[MAX], postfix[MAX];
    int choice, result;

    while(1)
    {
        printf("\n1. Convert and Evaluate");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                printf("Enter infix expression: ");
                scanf("%49s", infix);

                infixToPostfix(infix, postfix);

                printf("Postfix expression: %s\n", postfix);

                result = evaluatePostfix(postfix);

                printf("Result = %d\n", result);

                break;

            case 0:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
