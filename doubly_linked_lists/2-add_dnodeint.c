#include "lists.h"

/**
* add_dnodeint - function that adds a new node at the beginning of a ll
*
* @head: the head node
* @n: the new element
*
* Return:
* if successful, the address of the new element
* if it fails, return NULL
*/

dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	dlistint_t *current;

	current = malloc(sizeof(dlistint_t));
	if (current == NULL)
		return (NULL);

	current->n = n;
	current->prev = NULL;
	current->next = *head;

	if (*head != NULL)
		(*head)->prev = current;

	(*head) = current;

	return (current);
}
