#include "apc.h"


/* -------------------------------------- */
/* Validate number */
/* -------------------------------------- */

int num(char *s)
{
    int i = 0;

    /* Optional sign */
    if (s[i] == '+' || s[i] == '-')
    {
        i++;
    }

    /* At least one digit */
    if (s[i] == '\0')
    {
        return FAILURE;
    }

    /* Check all characters */
    for (; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}


/* -------------------------------------- */
/* Command line validation */
/* -------------------------------------- */


int cla_validation(int argc, char *argv[])
{
    // Check number of command line arguments
    if (argc != 4)
    {
        printf("Error: Invalid number of arguments.\n");
        printf("Usage: ./a.out operand1 operator operand2\n");
        return FAILURE;
    }

    // Check first operand
    if (num(argv[1]) == FAILURE)
    {
        printf("Error: Invalid first operand.\n");
        printf("Please enter a valid integer.\n");
        return FAILURE;
    }

    // Check operator length
    if (strlen(argv[2]) != 1)
    {
        printf("Error: Invalid operator.\n");
        printf("Supported operators: +  -  x  *  /\n");
        return FAILURE;
    }

    // Check valid operator
    if (argv[2][0] != '+' &&
        argv[2][0] != '-' &&
        argv[2][0] != '*' &&
        argv[2][0] != 'x' &&
        argv[2][0] != 'X' &&
        argv[2][0] != '/')
    {
        printf("Error: Unsupported operator '%s'.\n", argv[2]);
        printf("Supported operators: +  -  x  *  /\n");
        return FAILURE;
    }

    // Check second operand
    if (num(argv[3]) == FAILURE)
    {
        printf("Error: Invalid second operand.\n");
        printf("Please enter a valid integer.\n");
        return FAILURE;
    }

    return SUCCESS;
}

/* -------------------------------------- */
/* Create list */
/* -------------------------------------- */

void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    /* Skip sign */
    if (opr[0] == '+' || opr[0] == '-')
    {
        i++;
    }


    while (opr[i] != '\0')
    {
        insert_last(head,
                    tail,
                    opr[i] - '0');

        i++;
    }
}


/* -------------------------------------- */
/* Insert at beginning */
/* -------------------------------------- */

int insert_first(node **head,
                 node **tail,
                 int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }


    new->data = data;
    new->prev = NULL;
    new->next = NULL;


    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;

        *head = new;
    }


    return SUCCESS;
}


/* -------------------------------------- */
/* Insert at end */
/* -------------------------------------- */

int insert_last(node **head,
                node **tail,
                int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }


    new->data = data;
    new->prev = NULL;
    new->next = NULL;


    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;

        *tail = new;
    }


    return SUCCESS;
}


/* -------------------------------------- */
/* Remove leading zeros */
/* -------------------------------------- */

void remove_pre_zeros(node **head,
                      node **tail)
{
    node *temp;


    /*
     * Keep at least one zero.
     */
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        temp = *head;

        *head = (*head)->next;

        (*head)->prev = NULL;

        free(temp);
    }


    /*
     * Correct tail for safety.
     */
    if (*head == NULL)
    {
        *tail = NULL;
    }
    else
    {
        node *temp_tail = *head;

        while (temp_tail->next != NULL)
        {
            temp_tail = temp_tail->next;
        }

        *tail = temp_tail;
    }
}


/* -------------------------------------- */
/* Print list */
/* -------------------------------------- */

void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }


    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}


/* -------------------------------------- */
/* Find list length */
/* -------------------------------------- */

int list_len(node *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;

        head = head->next;
    }

    return count;
}


/* -------------------------------------- */
/* Compare two positive numbers */
/* -------------------------------------- */

int compare_list(node *head1,
                 node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);


    if (len1 > len2)
    {
        return OPERAND1;
    }


    if (len1 < len2)
    {
        return OPERAND2;
    }


    while (head1 != NULL &&
           head2 != NULL)
    {
        if (head1->data > head2->data)
        {
            return OPERAND1;
        }


        if (head1->data < head2->data)
        {
            return OPERAND2;
        }


        head1 = head1->next;
        head2 = head2->next;
    }


    return SAME;
}


/* -------------------------------------- */
/* Delete complete list */
/* -------------------------------------- */

int delete_list(node **head,
                node **tail)
{
    node *temp;


    while (*head != NULL)
    {
        temp = *head;

        *head = (*head)->next;

        free(temp);
    }


    *tail = NULL;

    return SUCCESS;
}


/* -------------------------------------- */
/* Increment linked-list number by 1 */
/* -------------------------------------- */

void increment(node **head,
               node **tail)
{
    node *temp = *tail;


    int carry = 1;


    while (temp != NULL && carry == 1)
    {
        int sum = temp->data + carry;

        temp->data = sum % 10;

        carry = sum / 10;

        temp = temp->prev;
    }


    /*
     * If carry remains, insert 1
     * at the beginning.
     */
    if (carry == 1)
    {
        insert_first(head,
                     tail,
                     carry);
    }
}