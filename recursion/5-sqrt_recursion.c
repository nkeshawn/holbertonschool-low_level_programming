#include "main.h"

/**
* find_root - function that finds the sqrt of a number
*
* @n: number to be find the square root of
* @x: current guess
*
* Return:
* if number has a root, return the root
* if number does not have a root, return -1
*/

int find_root(int n, int x)
{
	if (x * x == n)
	{
		return (x);
	}

	if (x * x > n)
	{
		return (-1);
	}

	return (find_root(n, x + 1));
}

/**
* _sqrt_recursion - function that returns the sqrt of a number
*
* @n: number to be rooted
*
* Return:
* if number has a root, return the root
* if number does not have a root, return -1
*/

int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	return (find_root(n, 0));
}
