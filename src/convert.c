
#include "apc.h"

int insert_at_last(Dlist **head, Dlist **tail,
                   unsigned char data)
{
    Dlist *new_node = malloc(sizeof(Dlist));

    if (new_node == NULL)
        return FAILURE;

    new_node->data = data;
    new_node->prev = *tail;
    new_node->next = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        (*tail)->next = new_node;
        *tail = new_node;
    }

    return SUCCESS;
}

int insert_at_first(Dlist **head, Dlist **tail,
                    unsigned char data)
{
    Dlist *new_node = malloc(sizeof(Dlist));

    if (new_node == NULL)
        return FAILURE;

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = *head;

    if (*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        (*head)->prev = new_node;
        *head = new_node;
    }

    return SUCCESS;
}

void free_list(Dlist **head, Dlist **tail)
{
    if (head == NULL)
        return;

    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    if (tail != NULL)
        *tail = NULL;
}

void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;

        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

int string_to_list(char *str, Dlist **head, Dlist **tail)
{
    if (str == NULL || *str == '\0')
        return FAILURE;

    int i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (str[i] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (!isdigit((unsigned char)str[i]))
        {
            free_list(head, tail);
            return FAILURE;
        }

        unsigned char digit = (unsigned char)(str[i] - '0');

        if (insert_at_last(head, tail, digit) == FAILURE)
        {
            free_list(head, tail);
            return FAILURE;
        }

        i++;
    }

    remove_leading_zeros(head, tail);

    return SUCCESS;
}

int compare_list(Dlist *head1, Dlist *head2)
{
    Dlist *t1 = head1;
    Dlist *t2 = head2;

    int len1 = 0;
    int len2 = 0;

    while (t1 != NULL)
    {
        len1++;
        t1 = t1->next;
    }

    while (t2 != NULL)
    {
        len2++;
        t2 = t2->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

int is_zero(Dlist *head)
{
    if (head == NULL)
        return 1;

    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("0");
        return;
    }

    while (head != NULL)
    {
        printf("%u", (unsigned int)head->data);
        head = head->next;
    }
}
