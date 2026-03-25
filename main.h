
/******************************************************************************
* File Name   : main.h
* Author      : Ann Maria Simon
* Date        : 11-Jan-2026
* Description : 
* Header file for large number arithmetic using doubly linked lists. 
* It defines the Dlist structure for storing individual digits of numbers 
* and declares all functions for linked list operations, arithmetic functions 
* (addition, subtraction, multiplication, division), and comparison operations.
******************************************************************************/


#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;

}Dlist;



/* function prototypes */
void insert_at_last(Dlist **head, Dlist **tail, int data);
void insert_at_first(Dlist **head, Dlist **tail, int data);
void print_list(Dlist *head);

/* YOUR COMPARE FUNCTIONS */
int count_nodes(Dlist *head);                 // count digits
int compare_data(Dlist *head1, Dlist *head2); // strcmp-like compare

void delete_list(Dlist **head, Dlist **tail);



int add_numbers(Dlist *head1, Dlist *tail1,
                 Dlist *head2, Dlist *tail2,
                 Dlist **rhead, Dlist **rtail);

int sub_numbers(Dlist *head1, Dlist *tail1,
                 Dlist *head2, Dlist *tail2,
                 Dlist **rhead, Dlist **rtail);

int mul_numbers(Dlist *head1, Dlist *tail1,
                 Dlist *head2, Dlist *tail2,
                 Dlist **rhead, Dlist **rtail);

int div_numbers(Dlist *head1, Dlist *tail1,
                 Dlist *head2, Dlist *tail2,
                 Dlist **rhead, Dlist **rtail);



#endif
