#include "main.h"

/**
* _strlen_recursion - function that returns length of a string
*
* @s: pointer to the first character in a string
*
* Return: length of string
*/


int _strlen_recursion(char *s)
{
	int length;

	length = 0;

	if (*s == '\0')
		return (0);

	length++;

	return (length + _strlen_recursion(s + 1));
}
