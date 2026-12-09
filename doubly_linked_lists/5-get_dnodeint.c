#include "lists.h"

/**
* get_dnodeint_at_index - function that returns node
*
* @head: pointer to the first node in a doubly ll
* @index: index of the node
*
* Return:
* if node exists, return n
* if node does not exist, return NULL
*/

dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int counter;

	counter = 0;

	while (head != NULL && counter < index)
	{
		head = head->next;
		counter++;
	}

	if (head == NULL)
		return (NULL);

	return (head);
}
