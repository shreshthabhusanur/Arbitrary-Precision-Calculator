
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0

typedef struct node
{
    unsigned char data;
    struct node *prev;
    struct node *next;
} Dlist;

/* Conversion and linked-list operations */
int string_to_list(char *str, Dlist **head, Dlist **tail);

int insert_at_first(Dlist **head, Dlist **tail,
                    unsigned char data);

int insert_at_last(Dlist **head, Dlist **tail,
                   unsigned char data);

int compare_list(Dlist *head1, Dlist *head2);

int is_zero(Dlist *head);

void remove_leading_zeros(Dlist **head, Dlist **tail);

void print_list(Dlist *head);

void free_list(Dlist **head, Dlist **tail);

/* Arithmetic operations */
int Add(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail);

int Sub(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail);

int Mul(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail);

int Div(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail);

/* Input validation */
int validate_args(int argc, char *argv[]);

#endif
