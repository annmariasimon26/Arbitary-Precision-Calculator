
/******************************************************************************
* File Name   : functions.c
* Author      : Ann Maria Simon
* Date        : 11-Jan-2026
* Description : 
* Implements all core operations for arithmetic on large numbers using 
* doubly linked lists. This includes insertion at first/last, printing, 
* deletion of lists, and arithmetic operations (addition, subtraction, 
* multiplication, division). Handles carry, borrow, and sign operations. 
* Also includes comparison function to support subtraction and division.
******************************************************************************/


#include "main.h"
/* Insert node at last (used for operands) */
void insert_at_last(Dlist **head, Dlist **tail,int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    //check
    if(new ==  NULL)
    {
        return; // since void cannot return value failure value -1 
    }
    //update data prev and next
    new->data = data;
    new->prev = *tail;
    new->next = NULL;

    if(*tail)
    {
        (*tail)->next =new;// old tail next points to new
    }
    else
    {
        *head = new;
    }
    *tail = new;
}

/* Insert node at first (for result) */
void insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
}

/* Print the list */
void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}
/* ----------------ADDITION FUNCTION----------------*/
int add_numbers(Dlist *head1, Dlist *tail1,
                 Dlist *head2, Dlist *tail2,
                 Dlist **rhead, Dlist **rtail)
{ 
// addition starts from least significant digit              
Dlist *temp1 = tail1;
Dlist *temp2 = tail2;
int car = 0;
int res;
//loop until numbers finish
   while(temp1 || temp2)
   {
    //when both digits exist
    if(temp1 != NULL && temp2 != NULL)
    {
        // add both when both are not equal to null
        res = temp1->data + temp2->data+car;
        

    }   
    else if(temp1 == NULL && temp2 != NULL) // when digit1 reaches to null already
    {
       res = 0+temp2->data+car;
        
    }
    else if(temp1 != NULL && temp2 == NULL)//when digit2 reaches null earlier
    {
        res =temp1->data +0+car;
        
    }
    car =0;//update 
    if(res>9) // if res value greater than 9 add carry 
    {
        insert_at_first(rhead,rtail,res%10);// call inseet function always  place last digit to store at particular node
        car = 1; // whenever this condition comes update carry
    }
    else
        {
            insert_at_first(rhead, rtail, res);
        }

        if (temp1)
            temp1 = temp1->prev;

        if (temp2)
            temp2 = temp2->prev;
    }

    if (car)
        insert_at_first(rhead, rtail, car);
return SUCCESS;
}

/* ----------------COMPARE FUNCTION----------------
/* Returns 1 if num1 >= num2, else 0 */
int compare_data(Dlist *head1, Dlist *head2)
{
    while (head1 && head1->data == 0) head1 = head1->next;
    while (head2 && head2->data == 0) head2 = head2->next;

    int count1 = 0, count2 = 0;
    Dlist *t1 = head1, *t2 = head2;

    while (t1) { count1++; t1 = t1->next; }
    while (t2) { count2++; t2 = t2->next; }

    if (count1 < count2) return 0;
    if (count1 > count2) return 1;

    while (head1 && head2)
    {
        if (head1->data < head2->data) return 0;
        if (head1->data > head2->data) return 1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 1;   // equal
}

/* ---------------- SUBTRACTION FUNCTION /* ----------------
/* head1 >= head2 is ASSUMED */
int sub_numbers(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **rhead, Dlist **rtail)
{
    int borrow = 0, res;
    int data1, data2;

    while (tail1 || tail2)
    {
        data1 = data2 = 0;

        if (tail1)
        {
            data1 = tail1->data - borrow;
            tail1 = tail1->prev;
        }

        if (tail2)
        {
            data2 = tail2->data;
            tail2 = tail2->prev;
        }

        if (data1 < data2)
        {
            res = (data1 + 10) - data2;
            borrow = 1;
        }
        else
        {
            res = data1 - data2;
            borrow = 0;
        }

        // Fixed: use correct function and no FAILURE check
        insert_at_first(rhead, rtail, res);
    }
 return SUCCESS;
}   
/* ----------------DELETE FUNCTION----------------*/
/* ----------------DELETE FUNCTION----------------*/
void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}

/* ----------------MULTIPLICATION FUNCTION----------------*/
int mul_numbers(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **rhead, Dlist **rtail)
{
    Dlist *t2 = tail2;
    int count = 0;

    Dlist *headR1 = NULL, *tailR1 = NULL;

    while (t2)
    {
        Dlist *t1 = tail1;
        Dlist *headR2 = NULL, *tailR2 = NULL;
        int carry = 0;

        /* shifting */
        for (int i = 0; i < count; i++)
            insert_at_first(&headR2, &tailR2, 0);

        while (t1)
        {
            int ret = t2->data * t1->data + carry;
            insert_at_first(&headR2, &tailR2, ret % 10);
            carry = ret / 10;
            t1 = t1->prev;
        }

        if (carry)
            insert_at_first(&headR2, &tailR2, carry);

        if (!headR1)
        {
            headR1 = headR2;
            tailR1 = tailR2;
        }
        else
        {
            Dlist *sumH = NULL, *sumT = NULL;

            add_numbers(headR1, tailR1, headR2, tailR2, &sumH, &sumT);

            delete_list(&headR1, &tailR1);
            delete_list(&headR2, &tailR2);

            headR1 = sumH;
            tailR1 = sumT;
        }

        count++;
        t2 = t2->prev;
    }

    *rhead = headR1;
    *rtail = tailR1;
    return SUCCESS;
}
/*--------------------DIVISION FUNCTION----------------*/
int div_numbers(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **rhead, Dlist **rtail)
{
    /* Division by zero check */
    if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
    {
        printf("Division by zero error\n");
        return FAILURE;
    }

    /* If dividend < divisor → result = 0 */
    if (!compare_data(head1, head2))
    {
        insert_at_last(rhead, rtail, 0);
        return SUCCESS;
    }

    Dlist *tempH = NULL, *tempT = NULL;
    Dlist *qhead = NULL, *qtail = NULL;

    /* Copy dividend into temp list */
    for (Dlist *t = head1; t; t = t->next)
        insert_at_last(&tempH, &tempT, t->data);

    int count = 0;

    /* Repeated subtraction */
    while (compare_data(tempH, head2))
    {
        Dlist *resH = NULL, *resT = NULL;

        sub_numbers(tempH, tempT, head2, tail2, &resH, &resT);

        tempH = resH;
        tempT = resT;

        count++;
    }

    /* Convert count to linked list */
    if (count == 0)
    {
        insert_at_last(rhead, rtail, 0);
        return SUCCESS;
    }

    while (count)
    {
        insert_at_first(&qhead, &qtail, count % 10);
        count /= 10;
    }

    *rhead = qhead;
    *rtail = qtail;

    return SUCCESS;
}
