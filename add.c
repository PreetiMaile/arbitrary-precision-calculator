#include "apc.h"

//performs the addition and stores the result in result result
void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1, *temp2 = tail2;
    int carry = 0, digi1, digi2;
    
    while (temp1 != NULL || temp2 != NULL)          //runs loop until temp1 & temp2 != NULL
    {
        digi1 = 0;
        digi2 = 0;
        if(temp1 != NULL)
        {
            digi1 = temp1->data;
            temp1 = temp1->prev;         // move temp1 to prev nodes
        }
        if(temp2 != NULL)                          
        {
            digi2 = temp2->data;             // fectch data from the node
            temp2 = temp2->prev;             // move temp2 to prev nodes
        }
            
    
        int sum = digi1 + digi2 + carry;        // add digi1, digi2
        carry = sum / 10;                       //updating carry value
        int res = sum % 10;                     

        insert_first(headR, tailR, res);        // insert res value into result list    
    }
    if(carry)       //if a carry is remaining after both pointers reachines null
        insert_first(headR, tailR, carry);          

    
}
