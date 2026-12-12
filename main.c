/*                                $ DOCUMENTATION $
====================================================================================================
									Project 1 : APC
====================================================================================================

Project Title : APC - Arbitrary precision calculator

Description:
	An APC can perform calculations on numbers of any size.
	This calculator/application is used to perform the arithmetic operations between two huge numbers.
	This avoids overflow and underflow errors that occurs in normal calculator.
	Inputs are passed thorugh CLA.
	Supports high precision arithmetic.
	Improves accuracy and reliability.

Features:
	-Performs Multiple operations as:
		1. Addition
		2. Substractin
		3. Multiplication
		4. Division
	- Handles both +ve and -ve operands, printing the result accoridingly
	- Sign handling for all the 4 operations
	-Input validation -> Detects invalid operands and operator.
	- Modular Design ->Separate functions/modules for addition, subtraction, multiplication, and division.

Usage:
	- passing input : ./a.out operand1 operator operand2
	Eg. ./a.out 23 + 44

Start Date : 17/11/2026
End Date : 30/11/2026

Author : Preeti Maile

Batch : 26019

================================================================================================================
*/


#include "apc.h"

static int is_zero_result(const node *head)
{
	return (head != NULL && head->data == 0 && head->next == NULL);
}

int main(int argc, char *argv[])
{
	node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

	// Validation
	if (!cla_validation(argc, argv))
	{
		printf("CLA Validation....[Failed]\n");
		return 0;
	}

	// Create 2 lists of operands
	create_list(argv[1], &head1, &tail1);
	create_list(argv[3], &head2, &tail2);

	// if operand has + - at start delete it from list
	if (argv[1][0] == '+' || argv[1][0] == '-')
	{
		delete_first(&head1, &tail1);
	}
	if (argv[3][0] == '+' || argv[3][0] == '-')
	{
		delete_first(&head2, &tail2);
	}

	// Remove pre zeros
	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);

	char oper = argv[2][0];				//stores the operator 
	if (argv[2][1] != '\0')
		oper = '\0';
	char sign1 = '+', sign2 = '+';		
	switch (oper)
	{
	case '+':
	{
		int res = SAME;					//stores the result of list comparison
		printf("Addition : ");

		if (argv[1][0] == '-')			//checking the sign of op1
			sign1 = '-';

		if (argv[3][0] == '-')			//checking the sign of op2
			sign2 = '-';

		if (sign1 == sign2)						//if - - or + + , perform addition
		{
			addition(tail1, tail2, &headR, &tailR);
			if (sign1 == '-' && !is_zero_result(headR))
				printf("-");
		}
		else									//if - + or + - , perform subtraction
		{
			res = compare_list(head1, head2);				

			if (res == OPERAND1)							//if operand1 > pass op1 as first operand for subtraction
				subtraction(tail1, tail2, &headR, &tailR);
			else if (res == OPERAND2)						//if operand2 > pass op2 as first operand for subtraction
				subtraction(tail2, tail1, &headR, &tailR);
			else
				insert_first(&headR, &tailR, 0);			//if both r equal directly store 0 to final result list

			if (res == OPERAND1 && sign1 == '-')
				printf("-");
			else if (res == OPERAND2 && sign2 == '-')
				printf("-");
		}

		print_list(headR);				//printing final result
		break;
	}

	case '-':
	{
		printf("Substraction : ");

		//checking the sign of operands and store to sign variables
		if (argv[1][0] == '-')
			sign1 = '-';

		if (argv[3][0] == '-')
			sign2 = '-';

		int res = compare_list(head1, head2);			//comparing both lists and storing in res
		int print_neg = 0;

		if (sign1 != sign2)									// if - + or + - for subtraction, perform addition
		{
			addition(tail1, tail2, &headR, &tailR);
			if (sign1 == '-' && !is_zero_result(headR))
				print_neg = 1;
		}
		else											//if - - or + + , perform subtraction
		{
			if (res == OPERAND1)
			{
				subtraction(tail1, tail2, &headR, &tailR);
				if (sign1 == '-' && !is_zero_result(headR))
					print_neg = 1;
			}
			else if (res == OPERAND2)
			{
				subtraction(tail2, tail1, &headR, &tailR);
				if (sign1 == '+' && !is_zero_result(headR))
					print_neg = 1;
			}
			else								 // if both are same
				insert_first(&headR, &tailR, 0); // store 0 in the result list
		}
		if (print_neg)
			printf("-");
		print_list(headR);				//printing final result list
		break;
	}
	case 'x':
	case 'X':
	case '*':
		printf("Multplication : ");

		//checking the sign of operands and storing in sign variables
		if (argv[1][0] == '-')		
			sign1 = '-';

		if (argv[3][0] == '-')
			sign2 = '-';

		multiplication(tail1, tail2, &headR, &tailR);    //performing multiplication

		//deciding sign of result			if - + or + - , result -> -ve
		if (sign1 != sign2 && !is_zero_result(headR))
			printf("-");

		print_list(headR);
		break;

	case '/':
		printf("Division : ");

		//checking and storing sign of operands 
		if (argv[1][0] == '-')
			sign1 = '-';

		if (argv[3][0] == '-')
			sign2 = '-';

		division(head1, head2, tail2, &headR, &tailR);			//performing division

		if (headR != NULL)
		{
			//deciding sign of result based on operands sign 
			if (sign1 != sign2 && !is_zero_result(headR))
				printf("-");

			print_list(headR);
		}
		break;

	default:							//if user enter invalid operator , to handle it default case is required
		printf("Invalid operator\n");
	}

	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);
	return 0;
}
