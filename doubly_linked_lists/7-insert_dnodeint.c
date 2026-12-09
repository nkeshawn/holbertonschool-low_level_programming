#include "lists.h"

/**
* insert_dnodeint_at_index - function that inserts new node at given position
*
* @h: pointer to the first node of a doubly ll
* @idx: index to add the new node
* @n: data to be added
*
* Return:
* if successful, address of the new node
* if it fails, return NULL
*/

dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *newNode;
	dlistint_t *current;
	unsigned int counter;

	counter = 0;

	if (idx == 0)
	{
		return (add_dnodeint(h, n));
	}

	newNode = malloc(sizeof(dlistint_t));
	if (newNode == NULL)
		return (NULL);

	newNode->n = n;
	current = *h;

	while (current != NULL && counter < idx - 1)
	{
		current = current->next;
		counter++;
	}

	if (current == NULL)
	{
		free(newNode);
		return (NULL);
	}

	newNode->prev = current;
	newNode->next = current->next;

	if (current->next != NULL)
		current->next->prev = newNode;

	current->next = newNode;

	return (newNode);
}
