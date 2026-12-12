#include "apc.h"

/*we are going to perform division operation using substraction untill the dividend becomes 0 or < divisior*/

//to perform division operation
void division(node *head1, node *head_op2, node *tail_op2, node **headR, node **tailR)
{
    node *head_op1 = NULL;                      //head ptr of list of operand1 for didision
    node *tail_op1 = NULL;
    node *head_sr = NULL;                       //stores the result of substraction
    node *tail_sr = NULL;
    node *temp1 = head1;                        //local referencial ptr to traverse through op1 list

    //to check whther operand 2 is 0 
    node *check_head = NULL, *check_tail = NULL;
    insert_first(&check_head, &check_tail, 0);          //list to comapre op2 

    if(compare_list(head_op2, check_head) == SAME)          //if op2 == 0 return and terminate the function
    {
        printf("ERROR : Divide by Zero\n");
        delete_list(&check_head, &check_tail);
        return;
    }
    delete_list(&check_head, &check_tail);
    int sub_count = 0;                      //keeps the track of no. of times sub is performed

    insert_last(&head_op1, &tail_op1, temp1->data);             //insert first digit of operand1 to op1 list

    //running the loop till we get op1 > op2 so that we can start to div
    while (compare_list(head_op1, head_op2) == OPERAND2)
    {
        if(temp1 == NULL || temp1->next == NULL)
            break;
        temp1 = temp1->next;
        insert_last(&head_op1, &tail_op1, temp1->data);
    }

    // if operand1 is > operand2 we should to division
    // div is ntg but sub the operand1 by op2 till op1 >op2
    while(temp1 != NULL)
    {
        sub_count = 0;                   //reset the sub_count to zero after terminating inner loops or after every iteration of outer loop
        
        while ((compare_list(head_op1, head_op2) == OPERAND1) || (compare_list(head_op1, head_op2) == SAME))
        {
            subtraction(tail_op1, tail_op2, &head_sr, &tail_sr);
            sub_count++;    

            delete_list(&head_op1, &tail_op1);      

            head_op1 = head_sr;             //storing sub res to op1 lsit
            tail_op1 = tail_sr;

            head_sr = tail_sr = NULL;           //clearing sub res to store next interation result
            if(head_op1 == NULL)                 //checking wether op1 lsit is empty to avoid illegal accessing
                break;
        }

        insert_last(headR, tailR, sub_count);       //storing sub_count (1st digit of quotient) to final result list

        temp1 = temp1->next;                        //moving to next node

        if(temp1 != NULL)                       //checking if not null
        {
            insert_last(&head_op1, &tail_op1, temp1->data);
            remove_pre_zeros(&head_op1);                //removing zeros of prev sub remainder
        }
    }
    delete_list(&head_op1, &tail_op1);
}