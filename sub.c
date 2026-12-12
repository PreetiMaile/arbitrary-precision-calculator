#include "apc.h"

//performs substraction and store result in final result lsit
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1, *temp2 = tail2; 
    int borrow = 0, digi1 = 0, digi2 = 0;       //initialinsing variable to zero

    // temp1 will never reach NULL before temp2 because greater operand is passed first
    while (temp1 != NULL)          
    {
        digi2 = 0;                      //updating digiti2 for every iteration
        digi1 = temp1->data;
        temp1 = temp1->prev;
        if(temp2 != NULL)               //update temp2 to prev only if temp2 != NULL o.w segmentation fault
        {
            digi2 = temp2->data;
            temp2 = temp2->prev;
        }
        if(borrow)
        {
            digi1 -= 1;     //substracting 1 from prev digi  6->5
            borrow = 0;     //reset borrow to zero 
        }
        if(digi1 < digi2)           //if digit1 < digit2 can't perform sub without borrowing
        {
            digi1 += 10;        //eg 5->15
            borrow = 1;         //updating borrow if we have borrowed
        }
        
        int sub = digi1 - digi2;
        insert_first(headR, tailR, sub);        //storing result inresult list
    }
    remove_pre_zeros(headR);            //removing pre zeros from the final result list
}

