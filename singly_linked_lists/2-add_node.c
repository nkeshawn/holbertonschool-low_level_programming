#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node - function that adds a new node to the beginning of ll
 *
 * @head: address of (pointer to the) first node
 * @str: string to be duplicated
 *
 * Return: 
 * if successful, the address of the new element
 * if it fails, NULL
 */

list_t *add_node(list_t **head, const char *str)
{
	list_t *newNode = malloc(sizeof(list_t));
	
	if (newNode == NULL)
		return (NULL);

	newNode->str = strdup(str);

	if ((*newNode).str == NULL)
	{
		free(newNode);
		return (NULL);
	}

	newNode->len = strlen(str);
	newNode->next = *head;
	*head = newNode;
	return (newNode);
}
