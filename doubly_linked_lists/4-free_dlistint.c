#include "lists.h"

/**
* free_dlistint - function that frees a ll
*
* @head: pointer to the first node of doubly ll
*
* Return: always nothing
*/


void free_dlistint(dlistint_t *head)
{
	dlistint_t *next;

	while (head != NULL)
	{
		next = head->next;
		free(head);
		head = next;
	}
}
