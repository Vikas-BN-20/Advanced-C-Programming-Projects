#include "apc.h"

/* Result = head1 / head2 (integer quotient). Divisor must not be zero.
 * Long division: bring down one digit at a time and count how many times
 * the divisor can be subtracted from the running remainder. */
void division(node *head1, node *head2, node **headR, node **tailR)
{
    node *headRem = NULL, *tailRem = NULL;
    node *headS, *tailS, *cur = head1, *tail2 = head2;
    int count;

    *headR = *tailR = NULL;

    if (head1 == NULL || head2 == NULL)
	return;

    while (tail2->next != NULL)
	tail2 = tail2->next;

    while (cur != NULL)
    {
	/* Bring down next digit */
	insert_last(&headRem, &tailRem, cur->data);
	remove_pre_zeros(&headRem);

	count = 0;
	while (compare_list(headRem, head2) != OPERAND2)   /* remainder >= divisor */
	{
	    headS = tailS = NULL;
	    subtraction(tailRem, tail2, &headS, &tailS);
	    delete_list(&headRem, &tailRem);
	    headRem = headS;
	    tailRem = tailS;
	    count++;
	}

	insert_last(headR, tailR, count);
	cur = cur->next;
    }

    remove_pre_zeros(headR);
    delete_list(&headRem, &tailRem);
}
