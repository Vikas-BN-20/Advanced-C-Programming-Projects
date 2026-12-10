#include "apc.h"

/* Result = list1 + list2  (result lists must be empty on entry) */
void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int carry = 0, sum;

    while (tail1 != NULL || tail2 != NULL || carry)
    {
	sum = carry;

	if (tail1 != NULL)
	{
	    sum += tail1->data;
	    tail1 = tail1->prev;
	}
	if (tail2 != NULL)
	{
	    sum += tail2->data;
	    tail2 = tail2->prev;
	}

	if (insert_first(headR, tailR, sum % 10) == FAILURE)
	{
	    printf("Error: Memory allocation failed.\n");
	    return;
	}
	carry = sum / 10;
    }

    if (*headR == NULL)
	insert_first(headR, tailR, 0);
}
