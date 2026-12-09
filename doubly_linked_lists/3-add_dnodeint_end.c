#include "lists.h"

/**
* add_dnodeint_end - function that adds a new node at the end of a ll
*
* @head: the head node
* @n: the new element
*
* Return:
* if successful, the address of the new element
* if it fails, return NULL
*/

dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *current;
	dlistint_t *tail;

	current = malloc(sizeof(dlistint_t));
	if (current == NULL)
		return (NULL);

	current->n = n;
	current->next = NULL;

	if (*head == NULL)
	{
		current->prev = NULL;
		*head = current;
		return (current);
	}

	tail = *head;
	while (tail->next != NULL)
	{
		tail = tail->next;
	}

	current->prev = tail;
	tail->next = current;

	return (current);
}
