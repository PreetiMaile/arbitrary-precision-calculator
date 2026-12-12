#include "apc.h"

//performs multiplication and stores result in result list
void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1, *temp2 = tail2;        //local referencial pointers to traverse both the lists from last-first node
    node *rhead1 = NULL, *rtail1 = NULL;        //to store result of after multpliying 1 digit of operand2
    node *rhead2 = NULL, *rtail2 = NULL;        //stores result of after multpliying 2nd digit of operand2
    node *fhead = NULL, *ftail = NULL;          //stores final result after addiding result1 and result2

    int carry = 0, flag = 0, add_zero = 0;      //required varaibles 

    while (temp2 != NULL)               //runs until operand2 (divisor) is not null
    {
        carry = 0;                      //reset carry after every nested iteration
        temp1 = tail1;
        while (temp1 != NULL)                  //runs undtil the last digit of dividend (op1)
        {
            int pro = temp1->data * temp2->data + carry;            //multiplying and adding carry
            if (pro > 9)                                            //if multiplicationis >9 store in carry
            {
                carry = pro / 10;
                pro = pro % 10;
            }
            else
                carry = 0;                                         //if multiplication is <9  rsert carry to 0

            // if flag is zero it means we need to store at res1
            if (!flag)
            {
                if (insert_first(&rhead1, &rtail1, pro) != SUCCESS)
                {
                    printf("Failed to insert nnode at first\n");
                    return;
                }
            }

            else                //else store at res2
            {
                if (insert_first(&rhead2, &rtail2, pro) != SUCCESS)
                {
                    printf("Failed to insert nnode at first\n");
                    return;
                }
            }
            temp1 = temp1->prev; // traversing temp1 (operand1) to prev digit
        }
        // if last * has any carry value i.e carry != 0 need to at it to the list
        if (carry)
        {
            if (!flag) // flag == 0
            {
                if (insert_first(&rhead1, &rtail1, carry) != SUCCESS)
                {
                    printf("Failed to insert nnode at first\n");
                    return;
                }
            }
            else // flag != 0
            {
                if (insert_first(&rhead2, &rtail2, carry) != SUCCESS)
                {
                    printf("Failed to insert nnode at first\n");
                    return;
                }
            }
        }
        // Adding zeros at the end for next numbers to be multiply
        for (int i = 0; i < add_zero; i++)
        {
            if (!flag) // flag == 0
            {
                if (insert_last(&rhead1, &rtail1, 0) != SUCCESS)
                {
                    printf("Failed to add zero at last\n");
                    return;
                }
            }
            else // flag != 0
            {
                if (insert_last(&rhead2, &rtail2, 0) != SUCCESS)
                {
                    printf("Failed to add zero at last\n");
                    return;
                }
            }
        }
        add_zero++; // incrementing zero for next iterations
        temp2 = temp2->prev;

        if((rhead1 != NULL) && (rhead2 != NULL))    //both should have data
        {
            //addiding res1 abd res2 of multpication
            addition(rtail1, rtail2, &fhead, &ftail);

            //deleting/clearing both the res list after addition
            delete_list(&rhead1, &rtail1);
            delete_list(&rhead2, &rtail2);

            //copy addtion result to res1 for futher multiplication
            rhead1 = fhead;
            rtail1 = ftail;
            
            fhead = NULL;
            ftail = NULL;
        }
        //making flag = 1, sp that all the further * should be stored in res2
        flag = 1;
    }
    //after all the multiplication storing actual result to final result list
    remove_pre_zeros(&rhead1);
    *headR = rhead1;
    *tailR = rtail1;
}

