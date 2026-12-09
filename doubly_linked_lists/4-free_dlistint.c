#include "lists.h"

/**
* free_dlistint - function that frees a ll
*
* @h: doubly linked list of integers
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
