/*
    Name:          M K JAYANTH KUMAR
    Project Title: Arbitrary Precision Calculator (APC)

    Description:
    Arbitrary Precision Calculator (APC) is a C-based console application designed to perform arithmetic operations on integers of arbitrary size.
    The project overcomes the limitations of standard C data types by representing large numbers using doubly linked lists. It supports addition,
    subtraction, multiplication, and division of positive and negative integers, along with operand and operator validation, sign handling, 
    and appropriate error handling. The project demonstrates the practical use of data structures, pointers, dynamic memory allocation, 
    and modular programming in C.
*/

#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL;
    node *tail1 = NULL;

    node *head2 = NULL;
    node *tail2 = NULL;

    node *headR = NULL;
    node *tailR = NULL;

    char sign1 = '+';
    char sign2 = '+';
    char result_sign = '+';
    char oper;

    int cmp;

    // Validate command line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Get sign of first operand
    if (argv[1][0] == '-')
    {
        sign1 = '-';
    }

    // Get sign of second operand
    if (argv[3][0] == '-')
    {
        sign2 = '-';
    }

    // Get arithmetic operator
    oper = argv[2][0];

    // Create linked lists for both operands
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    // Remove leading zeros
    remove_pre_zeros(&head1, &tail1);
    remove_pre_zeros(&head2, &tail2);

    // Convert -0 to +0
    if (head1 != NULL &&
        head1->data == 0 &&
        head1->next == NULL)
    {
        sign1 = '+';
    }

    if (head2 != NULL &&
        head2->data == 0 &&
        head2->next == NULL)
    {
        sign2 = '+';
    }

    // Compare magnitudes of both operands
    cmp = compare_list(head1, head2);

    switch (oper)
    {
        // Addition
        case '+':
            if (sign1 == sign2)
            {
                addition(tail1, tail2,
                         &headR, &tailR);

                result_sign = sign1;
            }
            else
            {
                if (cmp == SAME)
                {
                    insert_first(&headR, &tailR, 0);
                    result_sign = '+';
                }
                else
                {
                    subtraction(head1, tail1,
                                head2, tail2,
                                &headR, &tailR);

                    if (cmp == OPERAND1)
                    {
                        result_sign = sign1;
                    }
                    else
                    {
                        result_sign = sign2;
                    }
                }
            }

            break;

        // Subtraction
        case '-':
            if (sign1 != sign2)
            {
                addition(tail1, tail2,
                         &headR, &tailR);

                result_sign = sign1;
            }
            else
            {
                if (cmp == SAME)
                {
                    insert_first(&headR, &tailR, 0);
                    result_sign = '+';
                }
                else
                {
                    subtraction(head1, tail1,
                                head2, tail2,
                                &headR, &tailR);

                    if (cmp == OPERAND1)
                    {
                        result_sign = sign1;
                    }
                    else
                    {
                        if (sign1 == '+')
                        {
                            result_sign = '-';
                        }
                        else
                        {
                            result_sign = '+';
                        }
                    }
                }
            }

            break;

        // Multiplication
        case 'x':
        case 'X':
        case '*':
            multiplication(tail1, tail2,
                           &headR, &tailR);

            if (sign1 == sign2)
            {
                result_sign = '+';
            }
            else
            {
                result_sign = '-';
            }

            break;

        // Division
        case '/':
            if (division(head1, head2,
                         &headR, &tailR) == FAILURE)
            {
                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                return FAILURE;
            }

            if (sign1 == sign2)
            {
                result_sign = '+';
            }
            else
            {
                result_sign = '-';
            }

            break;

        default:
            printf("Invalid operator\n");

            delete_list(&head1, &tail1);
            delete_list(&head2, &tail2);

            return FAILURE;
    }

    // Print result
    printf("Result : ");

    // Do not print negative zero
    if (result_sign == '-' &&
        !(headR != NULL &&
          headR->data == 0 &&
          headR->next == NULL))
    {
        printf("-");
    }

    print_list(headR);

    // Free allocated memory
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return SUCCESS;
}