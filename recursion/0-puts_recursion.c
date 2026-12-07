#include "main.h"

/**
* _puts_recursion - function that prints a string
*
* @s: pointer to the first character in a string
*
* Return: always nothing
*/

void _puts_recursion(char *s)
{
	if (*s == '\0')
	{
		_putchar('\n');
		return;
	}

	_putchar(*s);

	_puts_recursion(s + 1);
}
