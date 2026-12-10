#include "hash_tables.h"

/**
* hash_table_create - function that creates a hash table
*
* @size: size of the array
*
* Return:
* if successful, pointer to the hash table
* if it fails, return NULL
*/

hash_table_t *hash_table_create(unsigned long int size)
{
	unsigned long int i;
	hash_table_t *table;

	i = 0;

	table = malloc(sizeof(hash_table_t));

	if (table == NULL)
		return (NULL);

	table->size = size;

	/**
	* hash_node_t * not the same as hash_node_t
	* when using malloc, need to initialise all elements to NULL
	* can try using calloc
	*/
	table->array = malloc(sizeof(hash_node_t *) * size);
	if (table->array == NULL)
	{
		free(table);
		return (NULL);
	}

	while (i < size)
	{
		table->array[i] = NULL;
		i++;
	}

	return (table);
}
