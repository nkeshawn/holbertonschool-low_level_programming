#include "main.h"

/**
* factorial - function that returns factorial
*
* @n: the number to factorialised
*
* Return:
* for number lower than 0, return -1
* for 0, return 1
* for positive numbers, return the factorial
*/

int factorial(int n)
{
	if (n < 0)
		return (-1);
	else if (n == 0)
		return (1);

	return (n * factorial(n - 1));
}
