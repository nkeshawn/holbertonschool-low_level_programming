#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * _strlen - function that counts the number of characters in a string
 *
 * @str: string
 *
 * Return: number of characters in the string
 */

unsigned int _strlen(const char *str)
{
	unsigned int count;

	count = 0;

	while (str[count] != '\0')
		count++;

	return (count);
}

/**
 * add_node_end - function that adds a new node to the end of ll
 *
 * @head: address of (pointer to the) first node
 * @str: string to be duplicated
 *
 * Return:
 * if successful, the address of the new element
 * if it fails, NULL
 */

list_t *add_node_end(list_t **head, const char *str)
{
	list_t *newNode = malloc(sizeof(list_t));
	list_t *lastNode;

	if (newNode == NULL)
		return (NULL);

	newNode->str = strdup(str);

	if ((*newNode).str == NULL)
	{
		free(newNode);
		return (NULL);
	}

	newNode->len = _strlen(str);
	newNode->next = NULL;

	if (*head == NULL)
	{
		*head = newNode;
		return (newNode);
	}

	lastNode = *head;
	while (lastNode->next != NULL)
		lastNode = lastNode->next;
	lastNode->next = newNode;
	return (newNode);
}
