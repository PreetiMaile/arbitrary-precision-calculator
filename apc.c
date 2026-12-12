#include<ctype.h>
#include "apc.h"

// Function definitions

//function to validate an operand (+/-/digits with at least one digit)
static int is_valid_operand(const char *arg)
{
    if (arg == NULL || arg[0] == '\0')
        return 0;

    size_t start = 0;
    if (arg[0] == '+' || arg[0] == '-')
    {
        if (arg[1] == '\0')
            return 0;
        start = 1;
    }

    for (size_t i = start; arg[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)arg[i]))
            return 0;
    }
    return 1;
}

//function to validate the cla arguments
int cla_validation(int argc, char *argv[])
{
    //checks whether user have enter all the required arguments or not
    if(argc != 4)
    {
        printf("Enter the valid arguments!\n");
        printf("Usage : ./apc [operand1] [operator] [operand2]\n");
        return FAILURE;
    }

    if(!is_valid_operand(argv[1]))
    {
        printf("Invalid Operand1\n");
        return FAILURE;
    }

    if(!is_valid_operand(argv[3]))
    {
        printf("Invalid Operand2\n");
        return FAILURE;
    }
    return SUCCESS;
}

//to crete the double link list
void create_list(char *opr, node **head, node **tail)
{
    for(int i=0; opr[i] != '\0'; i++)
    {
        // int num = atoi(opr[i]);
        insert_last(head, tail, opr[i] - '0');
    }
}

//inserting data/node at the last of list
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));       //allocating dynamic memory to new node
    
    if(new == NULL)                 //verifying whether memory is allocated or not 
        return FAILURE;
        
    new->data = data;           //updating fields of new node
    new->prev = NULL;
    new->next = NULL;
    
    if(*head == NULL)           //if list is empty insert new node at 1st position and return SUCCESS
    {
        *head = new;
        *tail = new;
        return  SUCCESS;
    }
    
    (*tail)->next = new;        //if not empty inseting at last by updating tail of list
    new->prev = *tail;
    *tail = new;
    return SUCCESS;
}

//inserting data/node at first position of the list
int insert_first(node **head, node **tail, int data)
{
    //1.create node
    node *new = malloc(sizeof(node));
    //2. checking if node is created or not
    if(new == NULL)
        return FAILURE;
    //3.updating data and link fileds of new node
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    //4.checking is list empty?
    if(*head == NULL)
    {
        //if head is empty update head and tail of list
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    //5. if head not empty
    //establish link between first node and new node
    new->next = *head;
    (*head)->prev = new;                //-> as highest precendence than *
    //new->next->prev = new;        //same as "(*head)->prev = new"
    *head = new;        //update head with new node
    return SUCCESS;
}

//to delete whole lsit
int delete_list(node **head, node **tail)
{
    //check if list is empty?
    if(*head == NULL)
        return FAILURE;
    
    //if list has multiple node delete last node
    while((*tail)->prev != NULL)
    {
        *tail = (*tail)->prev;
        free((*tail)->next);
        (*tail)->next = NULL;
    }
    
    //check if the list has only one node
    free(*tail);
    *tail = NULL;
    *head = NULL;
    return SUCCESS;
}

//deleting fisrt node of the list
int delete_first(node **head, node **tail)
{
    //1. check if list is empty
    if(*head == NULL)
        return FAILURE;
    // 2.if list has only one node
    if((*head)->next == NULL)
    {
        free(*head);
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
    // 3.if list has multiple nodes
    *head = (*head)->next;
    free((*head)->prev);
    (*head)->prev = NULL;
    return SUCCESS;
}

//to print the list node-by-node
void print_list(node *head)
{
    if(head == NULL)        //checking if the list is empty 
    {
        printf("List is Empty!!\n");
        return;
    }
    node *temp = head;      //local referal prt to traverse through lsit
    while(temp != NULL)
    {
        printf("%d",temp->data);                //printing data
        temp = temp->next;      //updating temp ptr with next node
    }
    printf("\n");
}

//to calculate length of the list
int list_len(node *head)
{
    node *temp = head;      //local referal ptr
    int len = 0;
    while(temp != NULL)
    {
        len++;
        temp = temp->next; 
    }
    return len;
}

//comparing two lists 
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);             //len of list1
    int len2 = list_len(head2);             //len of list2

    node *temp1 = head1, *temp2 = head2;        //local refercial pointers

    //comparing len of lists
    if(len1 > len2)                 //if len1 > return operand1      
        return  OPERAND1;
    else if(len1 < len2)            //if len2 > return operand2
        return  OPERAND2;

    //if length of 2 lists is same ww will compare lists digit by digit
    else
    {
        int digi1, digi2;
        while(temp1 != NULL)
        {
            digi1 = temp1->data;
            digi2 = temp2->data;

            if(digi1 > digi2)               //if digit1 > return operand1
                return  OPERAND1;
            else if(digi1 < digi2)          //if digit2 > return operand2
                return OPERAND2;
            else   
            { 
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
        }
         //is both the operands are same
        return SAME;
    }
}

//removes all the zeros prest at the start of operands
void remove_pre_zeros(node **head)
{
    if (head == NULL || *head == NULL)
        return;

    node *temp = *head;

    while(temp->data == 0 && temp->next != NULL)
    {
        node *prev = temp;

        *head = temp->next;
        temp = temp->next;

        temp->prev = NULL;
        free(prev);
    }
    // print_list(*head);
}
