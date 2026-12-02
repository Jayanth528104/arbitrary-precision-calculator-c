#include "apc.h"

/* Append a digit to the remainder and remove unnecessary leading zeros */
static void append_digit(node **head, node **tail, int digit)
{
    insert_last(head, tail, digit);
    remove_pre_zeros(head, tail);
}

/* Subtract divisor from remainder and return the new remainder */
static void subtract_once(node **rem_head, node **rem_tail,
                          node *div_head, node *div_tail)
{
    node *result_head = NULL;
    node *result_tail = NULL;

    subtraction(*rem_head, *rem_tail,
                div_head, div_tail,
                &result_head, &result_tail);

    delete_list(rem_head, rem_tail);

    *rem_head = result_head;
    *rem_tail = result_tail;
}

/* Perform long division of two arbitrary-precision numbers */
int division(node *head1, node *head2,
             node **headR, node **tailR)
{
    node *remainder_head = NULL;
    node *remainder_tail = NULL;

    node *temp = head1;

    node *div_tail = head2;

    int quotient_digit;
    int started = 0;

    while (div_tail != NULL &&
           div_tail->next != NULL)
    {
        div_tail = div_tail->next;
    }

    if (head2 != NULL &&
        head2->data == 0 &&
        head2->next == NULL)
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    if (head1 != NULL &&
        head1->data == 0 &&
        head1->next == NULL)
    {
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    while (temp != NULL)
    {
        append_digit(&remainder_head,
                     &remainder_tail,
                     temp->data);

        quotient_digit = 0;

        while (compare_list(remainder_head,
                            head2) != OPERAND2)
        {
            subtract_once(&remainder_head,
                          &remainder_tail,
                          head2,
                          div_tail);

            quotient_digit++;
        }

        if (quotient_digit != 0 || started == 1)
        {
            insert_last(headR,
                        tailR,
                        quotient_digit);

            started = 1;
        }

        temp = temp->next;
    }

    if (*headR == NULL)
    {
        insert_first(headR, tailR, 0);
    }

    remove_pre_zeros(headR, tailR);

    delete_list(&remainder_head,
                &remainder_tail);

    return SUCCESS;
}