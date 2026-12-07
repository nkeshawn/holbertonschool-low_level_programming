#include "main.h"

/**
* find_prime - function that checks for a prime number
*
* @n: number to evaluate
* @x: current guess
*
* Return:
* if is a prime number, return 1
* if is not a prime number, return 0
*/

int find_prime(int n, int x)
{	
	if (n == x)
	{
		return (1);
	}
	
	if (n % x == 0)
	{
		return (0);
	}

	return (find_prime(n, x + 1));
}

/**
* is_prime_number - function that checks for a prime number
*
* @n: number to evaluate
*
* Return:
* if is a prime number, return 1
* if is not a prime number, return 0
*/

int is_prime_number(int n)
{
	if (n <= 1)
		return (0);

	return (find_prime(n, 2));
}
