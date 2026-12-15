#include "apc.h"

// Function definitions

/* Validate command line arguments: ./a.out <operand1> <operator> <operand2> */
int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
    {
	printf("Error: Invalid number of arguments.\n");
	printf("Usage : %s <operand1> <operator> <operand2>\n", argv[0]);
	printf("Example: %s 123 + 456\n", argv[0]);
	printf("Operators: +  -  x (multiply, use 'x' or quoted '*')  /\n");
	return FAILURE;
    }

    /* Operator must be exactly one character and a supported one */
    if (strlen(argv[2]) != 1 || strchr("+-xX*/", argv[2][0]) == NULL)
    {
	printf("Error: Invalid operator '%s'. Use + - x /\n", argv[2]);
	return FAILURE;
    }

    /* Operands: optional leading '-', then digits only */
    for (int i = 1; i <= 3; i += 2)
    {
	int opno = (i == 1) ? 1 : 2;
	char *s = argv[i];

	if (s[0] == '-')
	    s++;

	if (s[0] == '\0')
	{
	    printf("Error: Operand %d is empty or has no digits.\n", opno);
	    return FAILURE;
	}

	for (int j = 0; s[j] != '\0'; j++)
	{
	    if (s[j] == '.')
	    {
		printf("Error: Operand %d ('%s') has a decimal point. Only integers are supported.\n", opno, argv[i]);
		return FAILURE;
	    }
	    if (s[j] < '0' || s[j] > '9')
	    {
		printf("Error: Operand %d ('%s') has invalid character '%c'. Only digits 0-9 are allowed.\n",
			opno, argv[i], s[j]);
		return FAILURE;
	    }
	}
    }

    /* Division by zero check (ignore the sign) */
    if (argv[2][0] == '/')
    {
	char *d = argv[3];
	if (d[0] == '-')
	    d++;
	int j = 0;
	while (d[j] == '0')
	    j++;
	if (d[j] == '\0')
	{
	    printf("Error: Division by zero is not allowed.\n");
	    return FAILURE;
	}
    }

    return SUCCESS;
}

/* Convert the digit string into a doubly linked list (one digit per node) */
void create_list(char *opr, node **head, node **tail)
{
    for (int i = 0; opr[i] != '\0'; i++)
    {
	if (insert_last(head, tail, opr[i] - '0') == FAILURE)
	{
	    printf("Error: Memory allocation failed.\n");
	    delete_list(head, tail);
	    return;
	}
    }
}

int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
	return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
	*tail = new;
    else
	(*head)->prev = new;

    *head = new;
    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
	return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail == NULL)
	*head = new;
    else
	(*tail)->next = new;

    *tail = new;
    return SUCCESS;
}

int delete_list(node **head, node **tail)
{
    if (*head == NULL)
    {
	*tail = NULL;
	return FAILURE;
    }

    node *temp;
    while (*head != NULL)
    {
	temp = *head;
	*head = (*head)->next;
	free(temp);
    }
    *tail = NULL;
    return SUCCESS;
}

void print_list(node *head)
{
    while (head != NULL)
    {
	printf("%d", head->data);
	head = head->next;
    }
}

/* Both lists must have pre-zeros removed.
 * Returns OPERAND1 if list1 is bigger, OPERAND2 if list2 is bigger, SAME if equal */
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
	return OPERAND1;
    if (len2 > len1)
	return OPERAND2;

    while (head1 != NULL && head2 != NULL)
    {
	if (head1->data > head2->data)
	    return OPERAND1;
	if (head2->data > head1->data)
	    return OPERAND2;
	head1 = head1->next;
	head2 = head2->next;
    }
    return SAME;
}

int list_len(node *head)
{
    int len = 0;
    while (head != NULL)
    {
	len++;
	head = head->next;
    }
    return len;
}

/* Remove leading zeros, but always keep at least one node ("0") */
void remove_pre_zeros(node **head)
{
    node *temp;
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
	temp = *head;
	*head = (*head)->next;
	(*head)->prev = NULL;
	free(temp);
    }
}
