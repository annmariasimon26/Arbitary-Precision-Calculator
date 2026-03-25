
/******************************************************************************
* File Name   : main.c
* Author      : Ann Maria Simon
* Date        : 11-Jan-2026
* Description : 
* Driver program to perform arithmetic operations on large numbers provided 
* as command-line arguments. Converts input strings into doubly linked lists 
* of digits, handles positive and negative signs, calls appropriate arithmetic 
* functions, and prints the result.
******************************************************************************/



#include "main.h"


/* ----------------VALIDATING NUMBER OF ARGUMENTS PASSED----------------*/
int main(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("Usage: ./a.out <num1> <operator> <num2>\n");
        return FAILURE;
    }

    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *rhead = NULL, *rtail = NULL;

    int sign1 = 1, sign2 = 1;
    
    /*Operand 1*/
   //1.sign check
    int start = 0;
     if(argv[1][0] == '-')
    {
    sign1 = -1;
    start = 1;
    }
    for(int i = start;argv[1][i] != '\0';i++)
    {
        int ret = (argv[1][i] - '0'); // atoi converts a string not a single character , reads until null, here we need digit-wise conversion
        insert_at_last(&head1,&tail1,ret);
    }

    /*Operand 2*/
    //1.sign check
    start = 0;
if(argv[3][0] == '-') 
{
    sign2 = -1;
    start = 1;
}
    for(int i =start;argv[3][i] != '\0';i++)
    {
        int ret = (argv[3][i] - '0');
        insert_at_last(&head2,&tail2,ret);

    }
   
   /* Operator check */
    switch (argv[2][0])
    {
        case '+':
            if(sign1 == sign2)
             {
            // Both positive or both negative → add
            add_numbers(head1, tail1, head2, tail2, &rhead, &rtail);
            if(sign1 == -1) 
            rhead->data *= -1;  // mark negative
             } else 
             {
            // Different signs → subtraction
            if(compare_data(head1, head2))
                sub_numbers(head1, tail1, head2, tail2, &rhead, &rtail);
            else
                sub_numbers(head2, tail2, head1, tail1, &rhead, &rtail);
            
            if(sign1 == -1) rhead->data *= -1;  // first negative
            else rhead->data *= 1;  // second negative → nothing
           }
        break;
        case '-':
             if(sign1 != sign2) {
            // Different signs → addition
            add_numbers(head1, tail1, head2, tail2, &rhead, &rtail);
            if(sign1 == -1) 
            rhead->data *= -1;
            } else 
            {
            // Same signs → subtraction
            if(compare_data(head1, head2))
             /* num1 >= num2 */
                sub_numbers(head1, tail1, head2, tail2, &rhead, &rtail);
            else
               /* num1 < num2 */
                sub_numbers(head2, tail2, head1, tail1, &rhead, &rtail);
            
            if(sign1 == -1) rhead->data *= -1;
        }
        break;
        case '*':
             mul_numbers(head1, tail1, head2, tail2, &rhead, &rtail);

            /* sign handling */
            if (sign1 != sign2)
                 rhead->data *= -1;
            break;

        case '/':
            div_numbers(head1, tail1, head2, tail2, &rhead, &rtail);

            /* sign handling */
            if (sign1 != sign2)
            rhead->data *= -1;
    break;

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }

    /* Print result */
    print_list(rhead);

    return SUCCESS;
}


