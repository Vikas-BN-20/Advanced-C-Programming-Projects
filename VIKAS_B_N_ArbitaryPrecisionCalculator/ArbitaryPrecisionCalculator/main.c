#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    int negative = 0, cmp;

    // Validation
    if (cla_validation(argc, argv) == FAILURE)
	return 1;

    // Create 2 lists of operands
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);
    if (head1 == NULL || head2 == NULL)
    {
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	return 1;
    }

    // Remove pre zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    switch(oper)
    {
	case '+':
	    addition(tail1, tail2, &headR, &tailR);
	    break;

	case '-':
	    cmp = compare_list(head1, head2);
	    if (cmp == OPERAND2)
	    {
		/* operand2 is bigger: compute (op2 - op1) and print minus sign */
		subtraction(tail2, tail1, &headR, &tailR);
		negative = 1;
	    }
	    else
		subtraction(tail1, tail2, &headR, &tailR);
	    break;

	case 'x':
	case 'X':
	case '*':
	    multiplication(tail1, tail2, &headR, &tailR);
	    break;

	case '/':
	    division(head1, head2, &headR, &tailR);
	    break;

	default:
	    printf("Invalid operator\n");
    }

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
