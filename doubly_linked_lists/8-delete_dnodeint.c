#include "lists.h"

/**
* delete_dnodeint_at_index - deletes the node at index
*
* @head: pointer to the first node of a doubly ll
* @index: index of node to be deleted
*
* Return:
* if successful, return 1
* if it fails, return -1
*/

int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *current;
	unsigned int counter;

	current = *head;
	counter = 0;

	if (*head == NULL)
		return (-1);

	while (current != NULL && counter < index)
	{
		current = current->next;
		counter++;
	}

	if (current == NULL)
		return (-1);

	if (current->next != NULL)
		current->next->prev = current->prev;

	if (current->prev != NULL)
		current->prev->next = current->next;
	else
		*head = current->next;

	free(current);
	return (1);
}
