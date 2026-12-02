#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0

#define SAME 0
#define OPERAND1 1
#define OPERAND2 2

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} node;

// Arithmetic functions
void addition(node *tail1, node *tail2,
              node **headR, node **tailR);

void subtraction(node *head1, node *tail1,
                 node *head2, node *tail2,
                 node **headR, node **tailR);

void multiplication(node *tail1, node *tail2,
                    node **headR, node **tailR);

int division(node *head1, node *head2,
             node **headR, node **tailR);

// Validation functions
int cla_validation(int argc, char *argv[]);
int num(char *s);

// Linked list functions
void create_list(char *opr, node **head, node **tail);

int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);

int delete_list(node **head, node **tail);

void print_list(node *head);

int compare_list(node *head1, node *head2);
int list_len(node *head);

void remove_pre_zeros(node **head, node **tail);

// Increment the number stored in a linked list
void increment(node **head, node **tail);

#endif