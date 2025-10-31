#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_EXPR_SIZE 100
#define MAX_STACK_SIZE 100 // MAXIMUM 100 ELEMENTS

//integral calculator test 
//Eron T










//structure for Numberstack
typedef struct
{
    int top;  //top will be last element in the stack  top equaling -1 
    double data[MAX_STACK_SIZE];
   
} NumberStack;

//stack function for numbers
void pushnumber(NumberStack* stack, double number)
{
    if (stack->top >= MAX_STACK_SIZE - 1) 
    {
        printf("Error: so\n");
        exit(EXIT_FAILURE);
     
        
    }
    else
    {
        stack->data[++(stack->top)] = number; //will go on to the next in the stack method configuration for push
    }
    
}

double popnumber(NumberStack* stack) 
{
    if (stack->top < 0) 
    {
        printf("Error: \n");
        
        exit(EXIT_FAILURE); 
       
    }
    else
    {
        return stack->data[(stack->top)--]; // decrements the top element or "pops" the elements
    }
    
}

// Stack for operators
typedef struct
{
    char data[MAX_STACK_SIZE];
    int top;
} OpStack;

void push_op(OpStack* stack, char value)
{
    if (stack->top >= MAX_STACK_SIZE - 1) 
    {
        printf("Error so\n");
        exit(EXIT_FAILURE);
     
    }
    stack->data[++(stack->top)] = value;
}

char pop_op(OpStack* stack) 
{
    if (stack->top < 0)
    {
        printf("Error su\n");
        exit(EXIT_FAILURE);
      
    }
    return stack->data[(stack->top)--];
}

//checks to see if stack is empty
char check_op(OpStack* stack)
{
    if (stack->top < 0)
    {
        return '\0';
    }
    else
    {
        return stack->data[stack->top];
    }
    
}

// Gives rank value to each function. Used to create a pemdas method.
int importance(char op) 
{
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// Convert infix to postfix converts to the polish notation for the stack method. A shunting yard algorithm
void rvspolish(char* infix, char* postfix)
{
    OpStack op_stack = { .top = -1 };
    int j = 0;

    //for() checks if it is not NULL terminator
    for (int i = 0; infix[i] != '\0'; i++) 
    {
        char token = infix[i];  //goes to infifix

        // Skips spaces
        if (token == ' ') continue;

        // If token is a number or variable, it will add to postfix
        if (isalnum(token) || token == '.')
        {
            postfix[j++] = token; //adds to postfix 
        }  
        else if (token == '(')
        {
            push_op(&op_stack, token);   //this will add ( to operator stack
        }
        else if (token == ')')
        {
            while (check_op(&op_stack) != '(') //loop continues until top of stack is left paranthesis
            {
                postfix[j++] = ' '; //separates numbers and opreators
                postfix[j++] = pop_op(&op_stack); //it will add the operator that is popped into postfix. stack will be decremented 
            }
            pop_op(&op_stack); // it will remove the '(' sign after many stack popping 
        }
        else {  // runs when the conditions are operators //( not inside paranthesis)
            postfix[j++] = ' '; //adds space in case of new input to the  code 
            while (importance(check_op(&op_stack)) >= importance(token))
            {
                postfix[j++] = pop_op(&op_stack); //gives priority to operators as for pemdas rules
                postfix[j++] = ' ';
            }
            push_op(&op_stack, token);//last operator will be pushed 
        }
    }
    
    // Pop all remaining given  operators
    while (op_stack.top >= 0) 
    {
        postfix[j++] = ' ';
        postfix[j++] = pop_op(&op_stack);
    }
    postfix[j] = '\0';
}

// Evaluate postfix expression
double evalrvspolish(char* postfix, double xvariable) 
{
    NumberStack num_stack = { .top = -1 }; //initialized to empty stack
    char* token = strtok(postfix, " "); //returns pointer to first token breaked apart

    while (token != NULL) {
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
            pushnumber(&num_stack, atof(token));  //converts to string into both positive and negative numbers
        }
        else if (token[0] == 'x') {
            pushnumber(&num_stack, xvariable); //pushes x value to stack 
        }
        else { // operator condition commands
            double b = popnumber(&num_stack); 
            double a = popnumber(&num_stack);
            switch (token[0]) {
            case '+': pushnumber(&num_stack, a + b); break;
            case '-': pushnumber(&num_stack, a - b); break;
            case '*': pushnumber(&num_stack, a * b); break;
            case '/':
                if (b == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                    return 0; //"rejects" division by zero
                }
                else
                {
                    pushnumber(&num_stack, a / b);
                }
                
                break;
            case '^': pushnumber(&num_stack, pow(a, b)); break;
            default:
                printf("Error %c\n", token[0]);
                exit(EXIT_FAILURE); //if none of conditions are inputted it will exit
                
                
            }
        }
        token = strtok(NULL, " "); // it is the next token after each iteration
    }

    return popnumber(&num_stack);
}

// Function to compute the integral using Simpson's Rule
double simpsonrule(char* infix, double a, double b, int n) 
{
   
    double h = (b - a) / n;
    double result = 0.0;
    char postfix[MAX_EXPR_SIZE];

    // Convert infix to postfix once
    rvspolish(infix, postfix);

    for (int i = 0; i <= n; i++) {
        double x = a + i * h;
        double functionvalue;

        char postfix_copy[MAX_EXPR_SIZE];
        strcpy(postfix_copy, postfix);          // Create a copy since strtok modifies the string
        functionvalue = evalrvspolish(postfix_copy, x);

        if (i == 0 || i == n)   //ensures f(a) and f(b) are met in simpson's rule
        {
            result += functionvalue;
        }
        else if (i % 2 == 0) {
            result += 2 * functionvalue;
        }
        else {
            result += 4 * functionvalue;
        }
    }

    result = (h / 3.0)*result;
    return result;
}

// Helper function evaluates postfix method
double evaluate_expression(char* expression)
{
    char postfix[MAX_EXPR_SIZE];
    rvspolish(expression,postfix);
    return evalrvspolish(postfix, 0);
}

int main() 
{
    char input[MAX_EXPR_SIZE];
    char infix[MAX_EXPR_SIZE];
   
    double a, b;

    printf("Integral Calculator\n");
    printf(" 'integral' for  definite integral\n");
    printf(" press 'q' to quit.\n");

    printf("- Enter multiplication arithmetic expressions with (*) ex: 3*4/2\n");
   

    while (1) 
    {
        printf("\ncalculator : ");
        fgets(input, MAX_EXPR_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline

        if (strcmp(input, "q") == 0) 

        {
            printf("Exiting calculator\n");
            break;
        }

        if (strcmp(input, "integral") == 0)
        {
            printf("Enter expression: ");
            fgets(infix, MAX_EXPR_SIZE, stdin);
            infix[strcspn(infix, "\n")] = '\0'; 

            printf("Upper Bound (b): ");
            scanf("%lf", &b);
            printf("lower Bound (a): ");
            scanf("%lf", &a);
            getchar(); //clears characters after scanf is passed

            double integral = simpsonrule(infix, a, b, 400000); // million little bit slower
            printf("The integral from %.2lf to %.2lf is: %.4lf\n", a, b, integral);
        }
        else 
        {
           ///normal calculator (pemdas)
            double result = evaluate_expression(input);
            printf("Result: %.4lf\n", result);
        }
    }

    return 0;
}
