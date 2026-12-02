#include "apc.h"

/* Function to perform addition */
void addition(node *tail1, node *tail2,
              node **headR, node **tailR)
{
    int carry = 0;

    /* Add while both operands have digits */
    while (tail1 != NULL && tail2 != NULL)
    {
        int sum = tail1->data +
                  tail2->data +
                  carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }


    /* Remaining digits of operand 1 */
    while (tail1 != NULL)
    {
        int sum = tail1->data + carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail1 = tail1->prev;
    }


    /* Remaining digits of operand 2 */
    while (tail2 != NULL)
    {
        int sum = tail2->data + carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail2 = tail2->prev;
    }


    /* Final carry */
    if (carry == 1)
    {
        insert_first(headR, tailR, 1);
    }
}