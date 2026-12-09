#include "lists.h"

/**
* dlistint_len - function that returns the number of elements in a ll
*
* @h: doubly linked list of integers
*
* Return: the number of elements
*/

size_t dlistint_len(const dlistint_t *h)
{
	int n;

	n = 0;

	while (h != NULL)
	{
		n++;
		h = h->next;
	}
	return (n);
}
