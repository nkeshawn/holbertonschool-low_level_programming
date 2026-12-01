#include <stddef.h>
#include "lists.h"

/**
 * list_len - function that returns the number of elements in a ll
 *
 * @h: pointer to the first node of a ll
 *
 * Return: number of elements in a ll
 */

size_t list_len(const list_t *h)
{
	size_t count;

	count = 0;

	while (h != NULL)
	{
		count++;
		h = h->next;
	}

	return (count);
}
