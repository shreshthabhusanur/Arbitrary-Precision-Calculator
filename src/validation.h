
#ifndef VALIDATION_H
#define VALIDATION_H

#include "apc.h"

static int is_valid_operand(const char *str)
{
    if (str == NULL || *str == '\0')
        return 0;

    int i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (str[i] == '\0')
        return 0;

    while (str[i] != '\0')
    {
        if (!isdigit((unsigned char)str[i]))
            return 0;

        i++;
    }

    return 1;
}

static int is_operand_zero(const char *str)
{
    int i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    while (str[i] != '\0')
    {
        if (str[i] != '0')
            return 0;

        i++;
    }

    return 1;
}

int validate_args(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: ./apc <number1> <operator> <number2>\n");
        printf("Operators: +, -, x, /\n");
        return FAILURE;
    }

    if (strlen(argv[2]) != 1 ||
        strchr("+-x/", argv[2][0]) == NULL)
    {
        printf("Error: Invalid operator.\n");
        return FAILURE;
    }

    if (!is_valid_operand(argv[1]))
    {
        printf("Error: Invalid first operand.\n");
        return FAILURE;
    }

    if (!is_valid_operand(argv[3]))
    {
        printf("Error: Invalid second operand.\n");
        return FAILURE;
    }

    if (argv[2][0] == '/' && is_operand_zero(argv[3]))
    {
        printf("Error: Division by zero is not allowed.\n");
        return FAILURE;
    }

    return SUCCESS;
}

#endif
