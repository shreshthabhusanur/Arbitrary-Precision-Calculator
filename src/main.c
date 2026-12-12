#include "apc.h"
#include "validation.h"
//The Arbitrary Precision Calculator (APC) is a command-line utility built in C that performs 
//arithmetic operations (+, -, *, /) on numbers of unlimited length using doubly linked lists, 
//overcoming the storage limits of standard primitive data types.
int main(int argc, char *argv[])
{
    if (validate_args(argc, argv) == FAILURE)
        return FAILURE;

    char *n1 = argv[1];
    char *n2 = argv[3];

    char op = argv[2][0];

    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    Dlist *res_head = NULL;
    Dlist *res_tail = NULL;

    /* Determine operand signs */
    int sign1 = (n1[0] == '-') ? -1 : 1;
    int sign2 = (n2[0] == '-') ? -1 : 1;

    int result_sign = 1;

    /* Convert strings into linked lists */
    if (string_to_list(n1, &head1, &tail1) == FAILURE ||
        string_to_list(n2, &head2, &tail2) == FAILURE)
    {
        printf("Error: Operand conversion failed.\n");

        free_list(&head1, &tail1);
        free_list(&head2, &tail2);

        return FAILURE;
    }

    int cmp = compare_list(head1, head2);
    int status = SUCCESS;

    switch (op)
    {
        case '+':

            if (sign1 == sign2)
            {
                status = Add(head1, tail1,
                             head2, tail2,
                             &res_head, &res_tail);

                result_sign = sign1;
            }
            else
            {
                if (cmp >= 0)
                {
                    status = Sub(head1, tail1,
                                 head2, tail2,
                                 &res_head, &res_tail);

                    result_sign = sign1;
                }
                else
                {
                    status = Sub(head2, tail2,
                                 head1, tail1,
                                 &res_head, &res_tail);

                    result_sign = sign2;
                }
            }

            break;

        case '-':

            if (sign1 != sign2)
            {
                status = Add(head1, tail1,
                             head2, tail2,
                             &res_head, &res_tail);

                result_sign = sign1;
            }
            else
            {
                if (cmp >= 0)
                {
                    status = Sub(head1, tail1,
                                 head2, tail2,
                                 &res_head, &res_tail);

                    result_sign = sign1;
                }
                else
                {
                    status = Sub(head2, tail2,
                                 head1, tail1,
                                 &res_head, &res_tail);

                    result_sign = -sign1;
                }
            }

            break;

        case 'x':

            status = Mul(head1, tail1,
                         head2, tail2,
                         &res_head, &res_tail);

            result_sign = sign1 * sign2;

            break;

        case '/':

            status = Div(head1, tail1,
                         head2, tail2,
                         &res_head, &res_tail);

            result_sign = sign1 * sign2;

            break;

        default:

            printf("Error: Invalid operator.\n");
            status = FAILURE;
            break;
    }

    if (status == FAILURE)
    {
        printf("Error: Arithmetic operation failed.\n");

        free_list(&head1, &tail1);
        free_list(&head2, &tail2);
        free_list(&res_head, &res_tail);

        return FAILURE;
    }

    /* Print result */
    printf("Result = ");

    if (result_sign < 0 && !is_zero(res_head))
        printf("-");

    print_list(res_head);

    printf("\n");

    /* Free allocated memory */
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&res_head, &res_tail);

    return SUCCESS;
}
