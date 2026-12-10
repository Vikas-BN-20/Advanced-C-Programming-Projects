#include "apc.h"

/* Result = list1 * list2 */
void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *t1, *t2 = tail2;
    node *headP, *tailP, *headN, *tailN;
    int shift = 0, carry, prod, i;

    *headR = *tailR = NULL;

    while (t2 != NULL)
    {
	headP = tailP = NULL;
	carry = 0;

	/* Place value zeros for this digit of operand 2 */
	for (i = 0; i < shift; i++)
	    insert_first(&headP, &tailP, 0);

	/* Multiply operand 1 with the current digit */
	for (t1 = tail1; t1 != NULL; t1 = t1->prev)
	{
	    prod = t1->data * t2->data + carry;
	    insert_first(&headP, &tailP, prod % 10);
	    carry = prod / 10;
	}
	if (carry)
	    insert_first(&headP, &tailP, carry);

	/* Result = Result + partial product */
	headN = tailN = NULL;
	addition(*tailR, tailP, &headN, &tailN);

	delete_list(headR, tailR);
	delete_list(&headP, &tailP);
	*headR = headN;
	*tailR = tailN;

	t2 = t2->prev;
	shift++;
    }

    if (*headR == NULL)
	insert_first(headR, tailR, 0);

    remove_pre_zeros(headR);
}
