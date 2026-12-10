#include "apc.h"

/* Result = list1 - list2
 * Condition: list1 >= list2 (caller makes sure of it) */
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0, d1, d2;

    while (tail1 != NULL)
    {
	d1 = tail1->data - borrow;
	d2 = (tail2 != NULL) ? tail2->data : 0;

	if (d1 < d2)
	{
	    d1 += 10;
	    borrow = 1;
	}
	else
	    borrow = 0;

	if (insert_first(headR, tailR, d1 - d2) == FAILURE)
	{
	    printf("Error: Memory allocation failed.\n");
	    return;
	}

	tail1 = tail1->prev;
	if (tail2 != NULL)
	    tail2 = tail2->prev;
    }

    if (*headR == NULL)
	insert_first(headR, tailR, 0);

    remove_pre_zeros(headR);
}
