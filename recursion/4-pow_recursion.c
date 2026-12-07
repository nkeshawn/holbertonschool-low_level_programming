#include "main.h"

/**
* _pow_recursion - function that returns value of x raised to power of y
*
* @x: base
* @y: power
*
* Return:
* for y lower than 0, return -1
* for y equals 0, return 1
* for positive numbers, return the exponentiation
*/

int _pow_recursion(int x, int y)
{
	if (y < 0)
		return (-1);

	else if (y == 0)
		return (1);
	
	return (x * _pow_recursion(x, y - 1));
}
