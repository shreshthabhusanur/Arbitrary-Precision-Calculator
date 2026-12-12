
#include "apc.h"

int Sub(Dlist *head1, Dlist *tail1,
        Dlist *head2, Dlist *tail2,
        Dlist **res_head, Dlist **res_tail)
{
    int cmp = compare_list(head1, head2);

    Dlist *t1;
    Dlist *t2;

    if (cmp >= 0)
    {
        t1 = tail1;
        t2 = tail2;
    }
    else
    {
        t1 = tail2;
        t2 = tail1;
    }

    int borrow = 0;

    while (t1 != NULL)
    {
        int d1 = t1->data - borrow;
        int d2 = (t2 != NULL) ? t2->data : 0;

        borrow = 0;

        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }

        int diff = d1 - d2;

        if (insert_at_first(res_head, res_tail,
                            (unsigned char)diff) == FAILURE)
        {
            free_list(res_head, res_tail);
            return FAILURE;
        }

        t1 = t1->prev;

        if (t2 != NULL)
            t2 = t2->prev;
    }

    remove_leading_zeros(res_head, res_tail);

    return SUCCESS;
}
