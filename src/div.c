
#include "apc.h"

int Div(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail)
{
    (void)tail1;

    if (head2 == NULL || is_zero(head2))
        return FAILURE;

    Dlist *curr = head1;

    Dlist *rem_head = NULL;
    Dlist *rem_tail = NULL;

    while (curr != NULL)
    {
        /* Bring down the next dividend digit */
        if (insert_at_last(&rem_head, &rem_tail,
                           curr->data) == FAILURE)
        {
            free_list(&rem_head, &rem_tail);
            free_list(res_head, res_tail);
            return FAILURE;
        }

        remove_leading_zeros(&rem_head, &rem_tail);

        int count = 0;

        /* Repeatedly subtract divisor */
        while (compare_list(rem_head, head2) >= 0)
        {
            Dlist *new_head = NULL;
            Dlist *new_tail = NULL;

            if (Sub(rem_head, rem_tail,
                    head2, tail2,
                    &new_head, &new_tail) == FAILURE)
            {
                free_list(&rem_head, &rem_tail);
                free_list(res_head, res_tail);
                return FAILURE;
            }

            free_list(&rem_head, &rem_tail);

            rem_head = new_head;
            rem_tail = new_tail;

            count++;
        }

        /* Avoid leading zeros in quotient */
        if (*res_head != NULL || count != 0)
        {
            if (insert_at_last(res_head, res_tail,
                               (unsigned char)count) == FAILURE)
            {
                free_list(&rem_head, &rem_tail);
                free_list(res_head, res_tail);
                return FAILURE;
            }
        }

        curr = curr->next;
    }

    free_list(&rem_head, &rem_tail);

    /* Quotient is zero */
    if (*res_head == NULL)
    {
        if (insert_at_last(res_head, res_tail, 0) == FAILURE)
            return FAILURE;
    }

    remove_leading_zeros(res_head, res_tail);

    return SUCCESS;
}
