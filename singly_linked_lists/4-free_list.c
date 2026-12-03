#include <stddef.h>
#include <stdlib.h>
#include "lists.h"

/**
 * free_list - function that frees a list
 *
 * @head: pointer to the first node
 *
 * Return: always nothing (successful)
 */

void free_list(list_t *head)
{
	list_t *current;
	list_t *nextNode;

	current = head;

	while (current != NULL)
	{
		nextNode = current->next;
		free(current->str);
		free(current);
		current = nextNode;
	}
}
