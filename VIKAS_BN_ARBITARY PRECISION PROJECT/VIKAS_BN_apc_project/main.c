/*

NAME : VIKAS B N 

PROJECT : Arbitrary Precision Calculator

DATE : 5/12/2026

DESCRIPTION : This is the main file which contains the main function. 
It takes command line arguments, validates them, creates linked lists for operands, performs the specified arithmetic operation, and prints the result.

*/





#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    int negative = 0, cmp, neg1 = 0, neg2 = 0;
    char *s1, *s2;

    // Validation
    if (cla_validation(argc, argv) == FAILURE)
	return 1;

    // Strip signs
    s1 = argv[1];
    s2 = argv[3];
    if (s1[0] == '-') { neg1 = 1; s1++; }
    if (s2[0] == '-') { neg2 = 1; s2++; }

    // Create 2 lists of operands (digits only)
    create_list(s1, &head1, &tail1);
    create_list(s2, &head2, &tail2);
    if (head1 == NULL || head2 == NULL)
    {
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	return 1;
    }

    // Remove pre zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // -0 is just 0
    if (head1->data == 0) neg1 = 0;
    if (head2->data == 0) neg2 = 0;

    char oper = argv[2][0];

    switch(oper)
    {
	case '-':
	    neg2 = !neg2;              /* a - b  =  a + (-b) */
	    if (head2->data == 0) neg2 = 0;
	    /* fall through */
	case '+':
	    if (neg1 == neg2)
	    {
		addition(tail1, tail2, &headR, &tailR);
		negative = neg1;
	    }
	    else
	    {
		cmp = compare_list(head1, head2);
		if (cmp == OPERAND2)
		{
		    subtraction(tail2, tail1, &headR, &tailR);
		    negative = neg2;
		}
		else
		{
		    subtraction(tail1, tail2, &headR, &tailR);
		    negative = (cmp == OPERAND1) ? neg1 : 0;
		}
	    }
	    break;

	case 'x':
	case 'X':
	case '*':
	    multiplication(tail1, tail2, &headR, &tailR);
	    negative = neg1 ^ neg2;
	    break;

	case '/':
	    division(head1, head2, &headR, &tailR);
	    negative = neg1 ^ neg2;
	    break;

	default:
	    printf("Invalid operator\n");
    }

    // Result 0 should never print as -0
    if (headR != NULL && headR->data == 0 && headR->next == NULL)
	negative = 0;

    if (headR != NULL)
    {
	printf("Result : ");
	if (negative)
	    printf("-");
	print_list(headR);
	printf("\n");
    }

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return 0;
}
