#include "apc.h"

/* Function to perform subtraction */
void subtraction(node *head1, node *tail1,
                 node *head2, node *tail2,
                 node **headR, node **tailR)
{
    int borrow = 0;
    int cmp;

    cmp = compare_list(head1, head2);

    /* Equal numbers */
    if (cmp == SAME)
    {
        insert_first(headR, tailR, 0);
        return;
    }

    /*
     * Always perform:
     *
     * larger number - smaller number
     */
    if (cmp == OPERAND2)
    {
        node *temp;

        temp = head1;
        head1 = head2;
        head2 = temp;

        temp = tail1;
        tail1 = tail2;
        tail2 = temp;
    }


    /* Subtract from right to left */
    while (tail1 != NULL)
    {
        int digit1 = tail1->data;
        int digit2 = 0;
        int result;

        if (tail2 != NULL)
        {
            digit2 = tail2->data;
        }

        digit1 = digit1 - borrow;

        if (digit1 < digit2)
        {
            digit1 = digit1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        result = digit1 - digit2;

        insert_first(headR, tailR, result);

        tail1 = tail1->prev;

        if (tail2 != NULL)
        {
            tail2 = tail2->prev;
        }
    }

    remove_pre_zeros(headR, tailR);
}