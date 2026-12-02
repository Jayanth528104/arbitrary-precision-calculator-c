#include "apc.h"

/* Function to perform multiplication */
void multiplication(node *tail1, node *tail2,
                    node **headR, node **tailR)
{
    node *temp;
    node *temp_res;
    node *temp_tail;

    node *res = NULL;
    node *res_tail = NULL;

    node *new_res;
    node *new_tail;

    int carry;
    int mul;
    int count = 0;


    /* -------------------------------------- */
    /* Check for zero */
    /* -------------------------------------- */

    // Check whether either operand is zero
if ((tail1 != NULL &&
     tail1->data == 0 &&
     tail1->prev == NULL) ||
    (tail2 != NULL &&
     tail2->data == 0 &&
     tail2->prev == NULL))
{
    insert_first(headR, tailR, 0);
    return;
}


    /* Process every digit of operand 2 */
    while (tail2 != NULL)
    {
        temp = tail1;

        temp_res = NULL;
        temp_tail = NULL;

        carry = 0;


        /* Multiply current digit with operand 1 */
        while (temp != NULL)
        {
            mul = (temp->data * tail2->data) + carry;

            insert_first(&temp_res,
                         &temp_tail,
                         mul % 10);

            carry = mul / 10;

            temp = temp->prev;
        }


        /* Remaining carry */
        if (carry != 0)
        {
            insert_first(&temp_res,
                         &temp_tail,
                         carry);
        }


        /* Add required zeros */
        for (int i = 0; i < count; i++)
        {
            insert_last(&temp_res,
                        &temp_tail,
                        0);
        }


        /* First partial product */
        if (res == NULL)
        {
            res = temp_res;
            res_tail = temp_tail;

            temp_res = NULL;
            temp_tail = NULL;
        }
        else
        {
            new_res = NULL;
            new_tail = NULL;

            addition(res_tail,
                     temp_tail,
                     &new_res,
                     &new_tail);

            delete_list(&res, &res_tail);
            delete_list(&temp_res, &temp_tail);

            res = new_res;
            res_tail = new_tail;
        }


        tail2 = tail2->prev;
        count++;
    }

    // Remove leading zeros from multiplication result
    remove_pre_zeros(&res, &res_tail);

    // Store final multiplication result
    *headR = res;
    *tailR = res_tail;
}