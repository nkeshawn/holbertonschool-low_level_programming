#include "lists.h"

/**
* print_dlistint - function that prints all the elements of a list
*
* @h: doubly linked list of integers
*
* Return: number of nodes
*/

size_t print_dlistint(const dlistint_t *h)
{
    int index;

    index = 0;

    while (h != NULL)
    {
        printf("%d\n", h -> n);
        h = h -> next;
        index++;
    }

    return (index);
}