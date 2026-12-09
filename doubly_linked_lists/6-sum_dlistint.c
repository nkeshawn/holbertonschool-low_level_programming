#include "lists.h"

/**
* sum_dlistint - function that sums all the data
*
* @head: pointer to the first node of the doubly ll
*
* Return:
* if list is empty, return 0
* if list is not empty, return sum of all the data
*/

int sum_dlistint(dlistint_t *head)
{
	int sum;

	sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}

	return (sum);
}
