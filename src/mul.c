
#include "apc.h"

int Mul(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail)
{
    if (is_zero(head1) || is_zero(head2))
    {
        return insert_at_first(res_head, res_tail, 0);
    }

    Dlist *t2 = tail2;

    Dlist *total_head = NULL;
    Dlist *total_tail = NULL;

    int zero_count = 0;

    while (t2 != NULL)
    {
        Dlist *part_head = NULL;
        Dlist *part_tail = NULL;

        int carry = 0;

        /* Add positional zeros */
        for (int i = 0; i < zero_count; i++)
        {
            if (insert_at_last(&part_head, &part_tail, 0) == FAILURE)
            {
                free_list(&part_head, &part_tail);
                free_list(&total_head, &total_tail);
                return FAILURE;
            }
        }

        Dlist *t1 = tail1;

        /* Multiply digit by digit */
        while (t1 != NULL)
        {
            int product = (t1->data * t2->data) + carry;

            int digit = product % 10;
            carry = product / 10;

            if (insert_at_first(&part_head, &part_tail,
                                (unsigned char)digit) == FAILURE)
            {
                free_list(&part_head, &part_tail);
                free_list(&total_head, &total_tail);
                return FAILURE;
            }

            t1 = t1->prev;
        }

        if (carry > 0)
        {
            if (insert_at_first(&part_head, &part_tail,
                                (unsigned char)carry) == FAILURE)
            {
                free_list(&part_head, &part_tail);
                free_list(&total_head, &total_tail);
                return FAILURE;
            }
        }

        if (total_head == NULL)
        {
            total_head = part_head;
            total_tail = part_tail;
        }
        else
        {
            Dlist *new_head = NULL;
            Dlist *new_tail = NULL;

            if (Add(total_head, total_tail,
                    part_head, part_tail,
                    &new_head, &new_tail) == FAILURE)
            {
                free_list(&part_head, &part_tail);
                free_list(&total_head, &total_tail);
                return FAILURE;
            }

            free_list(&total_head, &total_tail);
            free_list(&part_head, &part_tail);

            total_head = new_head;
            total_tail = new_tail;
        }

        t2 = t2->prev;
        zero_count++;
    }

    *res_head = total_head;
    *res_tail = total_tail;

    remove_leading_zeros(res_head, res_tail);

    return SUCCESS;
}
