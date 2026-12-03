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
	list_t *temp;

	if (head != NULL)
	{
		temp = head;
		head = head->next;
		free(temp);
	}
}
