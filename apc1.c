/*
    Name        : Priyanka Thankachan
    Date        : 25/10/2026
    Description : Arbitrary Precision Calculator to handle large numbers.
    Sample I/O  : 1.Add: ./a.out 123456789012345 + 987654321098765 
    
                  2.Sub: ./a.out 987654321098765 - 123456789012345 

                  3.Mul: ./a.out 12345 * 67890 

                  4.Div: ./a.out 98765432 / 12345
    Sample O/P  :  1111111110111110(+)
                   864197532086420(-)
		   838102050(*)
		   8000(/)
*/

#include <stdio.h>    // Include standard input/output library for printf and other I/O operations
#include <stdlib.h>   // Include standard library for memory allocation functions like malloc and free
#include <string.h>   // Include string handling library for strcmp and string manipulations
#include <ctype.h>    // Include character type checking library for isdigit function

#define SUCCESS 0     // Define a macro constant representing success execution status
#define FAILURE -1    // Define a macro constant representing failure execution status

/* Doubly linked list structure for storing large numbers digit by digit */
typedef struct node
{
    int digit_val;           // Variable to store an individual numerical digit (0-9)
    struct node *prev_node;  // Pointer reference to the previous node in the doubly linked list
    struct node *next_node;  // Pointer reference to the next node in the doubly linked list
} Dlist;

/* Function declarations for various mathematical and helper routines */
int dl_insert_last(Dlist **head, Dlist **tail, int data);
int convert(char str[], Dlist **head1, Dlist **tail1);
void print_list(Dlist *head);
int validate_args(char *argv[]);
int dl_insert_first(Dlist **head, Dlist **tail, int data);
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail);
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail);
int compare(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);
int dl_delete_first(Dlist **head, Dlist **tail);
int dl_delete_list(Dlist **head, Dlist **tail);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res2_head, Dlist **res2_tail);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail);
void remove_zeroes(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);

/* Main entry point function where program execution begins */
int main(int argc, char *argv[])
{
    Dlist *head1 = NULL; // Initialize head pointer for the first input operand list to NULL
    Dlist *tail1 = NULL; // Initialize tail pointer for the first input operand list to NULL

    Dlist *head2 = NULL; // Initialize head pointer for the second input operand list to NULL
    Dlist *tail2 = NULL; // Initialize tail pointer for the second input operand list to NULL

    Dlist *res_head = NULL; // Initialize head pointer for the final result list to NULL
    Dlist *res_tail = NULL; // Initialize tail pointer for the final result list to NULL

    printf("ARBITRARY PRECISION CALCULATOR\n"); // Print title text banner to console

    // Check if the total number of command-line arguments provided is not equal to 4
    if (argc != 4)
    {
        printf("Invalid no of arguments\n"); // Print error message for incorrect argument count
        return 0; // Terminate execution
    }
    
    // Call validation function to check if arguments contain valid digits and operators
    if (validate_args(argv) == FAILURE)
    {
        printf("Invalid Arguments\n"); // Print validation error message
        return 0; // Terminate execution
    }
    
    // Convert the first command-line argument string into a doubly linked list
    convert(argv[1], &head1, &tail1);
    // Convert the third command-line argument string into a doubly linked list
    convert(argv[3], &head2, &tail2);
    
    int sign1 = 1, sign2 = 1; // Initialize flags for tracking signs of both operands as positive (+1)
    if (argv[1][0] == '-')
        sign1 = -1; // Mark sign1 as negative (-1) if the first number starts with a minus sign
    if (argv[3][0] == '-')
        sign2 = -1; // Mark sign2 as negative (-1) if the second number starts with a minus sign

    // Check if the requested arithmetic operation symbol is addition (+)
    if (strcmp(argv[2], "+") == 0)
    {
        printf("Operation : Addition\n");
        printf("Result : ");
        // Condition: If both operand numbers are positive
        if ((sign1 > 0) && (sign2 > 0))
        {
            addition(&head1, &tail1, &head2, &tail2, &res_head, &res_tail); // Perform addition
            print_list(res_head); // Print the resulting list
        }
        // Condition: If both operand numbers are negative
        else if ((sign1 < 0) && (sign2 < 0))
        {
            printf("-"); // Print negative sign for the result
            addition(&head1, &tail1, &head2, &tail2, &res_head, &res_tail); // Perform addition
            print_list(res_head); // Print the resulting list
        }
        // Condition: If first operand is positive and second operand is negative
        else if ((sign1 > 0) && (sign2 < 0))
        {
            int i = compare(&head1, &tail1, &head2, &tail2); // Compare magnitude of both numbers
            if (i == 0)
                printf("0\n"); // If both are equal, difference/sum behavior yields 0
            else if (i == 1)
            {
                subtraction(&head1, &tail1, &head2, &tail2, &res_head, &res_tail); // Subtract smaller from larger
                print_list(res_head);
            }
            else if (i == 2)
            {
                printf("-"); // Print negative sign if second operand magnitude is larger
                subtraction(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);
                print_list(res_head);
            }
        }
        // Condition: If first operand is negative and second operand is positive
        else if ((sign1 < 0) && (sign2 > 0))
        {
            int i = compare(&head1, &tail1, &head2, &tail2);
            if (i == 0)
                printf("0\n");
            else if (i == 1)
            {
                printf("-");
                subtraction(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
                print_list(res_head);
            }
            else if (i == 2)
            {
                subtraction(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);               
                print_list(res_head);
            }
        }   
        res_head = NULL; // Reset result head pointer
        res_tail = NULL; // Reset result tail pointer
    }
    // Check if the requested arithmetic operation symbol is subtraction (-)
    else if (strcmp(argv[2], "-") == 0)
    {
        printf("Operation : Subtraction\n");
        printf("Result : ");
        // Condition: If both operands are positive
        if ((sign1 > 0) && (sign2 > 0))
        {
            subtraction(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
            print_list(res_head);
        }
        // Condition: If both operands are negative
        else if ((sign1 < 0) && (sign2 < 0))
        {
            subtraction(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);               
            print_list(res_head);
        }
        // Condition: If first is positive and second is negative
        else if ((sign1 > 0) && (sign2 < 0))
        {
            addition(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);
            print_list(res_head);
        }
        // Condition: If first is negative and second is positive
        else if ((sign1 < 0) && (sign2 > 0))
        {
            printf("-");
            addition(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);
            print_list(res_head);
        }
        res_head = NULL;
        res_tail = NULL;
    }
    // Check if the requested arithmetic operation symbol is multiplication (*)
    else if (strcmp(argv[2], "x") == 0)
    {
        printf("Operation : Multiplication\n");
        printf("Result : ");
        multiplication(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
        // If product of signs is negative, print negative sign
        if ((sign1 * sign2) < 0)
            printf("-");
        print_list(res_head);
        res_head = NULL;
        res_tail = NULL;
    }
    // Check if the requested arithmetic operation symbol is division (/)
    else if (strcmp(argv[2], "/") == 0)
    {
        printf("Operation : Division\n");
        printf("Result : ");
        division(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
        // If quotient sign product is negative, print negative sign
        if ((sign1 * sign2) < 0)
            printf("-");
        print_list(res_head);
        res_head = NULL;
        res_tail = NULL;
    }
    return 0; // Return 0 to indicate successful completion of main function
}

/* Function to perform addition of two large numbers stored in doubly linked lists */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    remove_zeroes(head1, tail1, head2, tail2); // Strip leading unnecessary zeros from operands
    Dlist *curr1 = *tail1;                     // Set working pointer curr1 to tail of first list
    Dlist *curr2 = *tail2;                     // Set working pointer curr2 to tail of second list
    Dlist *temp_h = NULL;                      // Temporary head pointer for constructing result list
    Dlist *temp_t = NULL;                      // Temporary tail pointer for constructing result list

    int carry_val = 0;                         // Initialize arithmetic carry variable to 0
    // Loop to add corresponding digits from right to left while both lists have nodes
    while ((curr1 != NULL) && (curr2 != NULL))
    {
        int sum = (curr1->digit_val) + (curr2->digit_val) + carry_val; // Add digits and previous carry
        if (sum > 9)
        {
            carry_val = 1;     // Set carry to 1 if sum is 10 or greater
            sum = sum % 10;    // Keep only the units place digit
        }
        else
        {
            carry_val = 0;     // Otherwise, reset carry to 0
        }

        dl_insert_first(&temp_h, &temp_t, sum); // Insert computed digit at the beginning of result list
        curr1 = curr1->prev_node;               // Move pointer backward in first list
        curr2 = curr2->prev_node;               // Move pointer backward in second list
    }
    
    // If both lists are fully traversed and a final carry of 1 remains
    if ((curr1 == NULL) && (curr2 == NULL) && carry_val == 1)
    {
        dl_insert_first(&temp_h, &temp_t, carry_val);
        *res_head = temp_h;
        *res_tail = temp_t;
        return SUCCESS;
    }

    // Process remaining digits of the first list if it is longer than the second
    while (curr1 != NULL)
    {
        int sum = (curr1->digit_val) + carry_val;
        if (sum > 9)
        {
            carry_val = 1;
            sum = sum % 10;
        }
        else
        {
            carry_val = 0;
        }
        dl_insert_first(&temp_h, &temp_t, sum);
        curr1 = curr1->prev_node;
    }
    
    // Check if carry remains after finishing remaining digits of list 1
    if ((curr1 == NULL) && carry_val == 1)
    {
        dl_insert_first(&temp_h, &temp_t, carry_val);
        *res_head = temp_h;
        *res_tail = temp_t;
        return SUCCESS;
    }

    // Process remaining digits of the second list if it is longer than the first
    while (curr2 != NULL)
    {
        int sum = (curr2->digit_val) + carry_val;
        if (sum > 9)
        {
            carry_val = 1;
            sum = sum % 10;
        }
        else
        {
            carry_val = 0;
        }
        dl_insert_first(&temp_h, &temp_t, sum);
        curr2 = curr2->prev_node;
    }
    
    // Check if carry remains after finishing remaining digits of list 2
    if ((curr2 == NULL) && carry_val == 1)
    {
        dl_insert_first(&temp_h, &temp_t, carry_val);
        *res_head = temp_h;
        *res_tail = temp_t;
        return SUCCESS;
    }

    *res_head = temp_h; // Assign final result head pointer
    *res_tail = temp_t; // Assign final result tail pointer
    return SUCCESS;
}

/* Function to compare two large numbers to determine which is larger */
int compare(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    int len1 = 0, len2 = 0;                    // Initialize length counters for both numbers
    remove_zeroes(head1, tail1, head2, tail2); // Clean leading zeros before comparison
    Dlist *curr1 = *head1;
    Dlist *curr2 = *head2;

    // Count total digits/nodes in the first number list
    while (curr1 != NULL)
    {
        len1++;
        curr1 = curr1->next_node;
    }
    // Count total digits/nodes in the second number list
    while (curr2 != NULL)
    {
        len2++;
        curr2 = curr2->next_node;
    }

    // Return 1 if the first number has more digits (is larger)
    if (len1 > len2)
        return 1;
    // Return 2 if the second number has more digits (is larger)
    else if (len2 > len1)
        return 2;
    else // If digit counts are equal, compare digit values sequentially from left to right
    {
        curr1 = *head1;
        curr2 = *head2;

        while (curr1 != NULL && curr2 != NULL)
        {
            if (curr1->digit_val > curr2->digit_val)
                return 1; // First number is greater at this digit position
            else if (curr2->digit_val > curr1->digit_val)
                return 2; // Second number is greater at this digit position
            else
            {
                curr1 = curr1->next_node;
                curr2 = curr2->next_node;
            }
        }
        return 0; // Return 0 if both numbers are completely identical
    }
}

/* Function to perform precise subtraction between two large numbers */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    int cmp_status = compare(head1, tail1, head2, tail2); // Compare operand magnitudes
    Dlist *temp_h = NULL;
    Dlist *temp_t = NULL;

    // If both numbers are equal, the subtraction result is 0
    if (cmp_status == 0)
    {
        dl_insert_first(res_head, res_tail, 0);
        return SUCCESS;
    }

    Dlist *curr1;
    Dlist *curr2;

    // If second number is greater than first, print '-' and assign pointers accordingly
    if (cmp_status == 2)
    {
        printf("-"); 
        curr1 = *tail2;
        curr2 = *tail1;
    }
    else // Otherwise first number is greater
    {
        curr1 = *tail1;
        curr2 = *tail2;
    }

    int borrow_val = 0; // Initialize subtraction borrow value to 0
    int diff;

    // Traverse lists from right to left performing subtraction with borrow handling
    while (curr1 != NULL && curr2 != NULL)
    {
        if ((curr1->digit_val - borrow_val) < (curr2->digit_val))
        {
            diff = (curr1->digit_val) - (curr2->digit_val) + 10 - borrow_val; // Borrow 10 from higher place value
            dl_insert_first(&temp_h, &temp_t, diff);
            borrow_val = 1; // Set borrow flag for next higher position
        }
        else
        {
            diff = (curr1->digit_val) - (curr2->digit_val) - borrow_val;
            dl_insert_first(&temp_h, &temp_t, diff);
            borrow_val = 0; // Reset borrow flag
        }

        curr1 = curr1->prev_node;
        curr2 = curr2->prev_node;
    }

    // Process remaining digits of the larger number
    while (curr1 != NULL)
    {
        int diff = (curr1->digit_val) - borrow_val;
        if (diff < 0)
        {
            diff = diff + 10;
            borrow_val = 1;
        }
        else
        {
            borrow_val = 0;
        }
        dl_insert_first(&temp_h, &temp_t, diff);
        curr1 = curr1->prev_node;
    }

    // Clean up any unnecessary leading zeros generated in the difference result
    Dlist *dummy_head2 = NULL, *dummy_tail2 = NULL;
    remove_zeroes(&temp_h, &temp_t, &dummy_head2, &dummy_tail2);

    *res_head = temp_h; // Assign final result head
    *res_tail = temp_t; // Assign final result tail
    return SUCCESS;
}

/* Function to safely delete the first node of a doubly linked list */
int dl_delete_first(Dlist **head, Dlist **tail)
{
    if ((*head) == NULL || (*tail) == NULL)
        return FAILURE; // Return failure if list is already empty
        
    if ((*head) == (*tail))
    {
        Dlist *temp = *head;
        *head = NULL;
        *tail = NULL;
        free(temp); // Free memory if only one node exists
        return SUCCESS;
    }
    else
    {
        Dlist *temp = *head;
        *head = temp->next_node; // Shift head to next node
        free(temp);              // Free old head node memory
        (*head)->prev_node = NULL; // Clear prev pointer of new head
        return SUCCESS;
    }
    return FAILURE;
}

/* Function to multiply two large numbers using standard column multiplication logic */
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res2_head, Dlist **res2_tail)
{
    remove_zeroes(head1, tail1, head2, tail2); // Clean leading zeros before multiplying
    Dlist *curr1 = *tail1;
    Dlist *curr2 = *tail2;
    Dlist *res1_head = NULL;
    Dlist *res1_tail = NULL;
    dl_insert_first(res2_head, res2_tail, 0); // Initialize accumulator result list with 0

    int shift_count = 0;
    
    // Iterate through each digit of the second multiplier from right to left
    while (curr2 != NULL)
    {
        int carry_val = 0; // Reset carry to zero at the start of each digit row
        res1_head = NULL;
        res1_tail = NULL;

        while (curr1 != NULL)
        {
            int product = (curr1->digit_val) * (curr2->digit_val) + carry_val; // Multiply digits and add carry
            carry_val = product / 10;   // Calculate new carry
            product = product % 10;     // Keep single digit place value

            dl_insert_first(&res1_head, &res1_tail, product);
            curr1 = curr1->prev_node;
        }

        if (carry_val != 0)
        {
            dl_insert_first(&res1_head, &res1_tail, carry_val);
            carry_val = 0;
        }
        
        int i = shift_count;
        // Append placeholder zeros for shift place values in multiplication rows
        while (i != 0)
        {
            dl_insert_last(&res1_head, &res1_tail, 0);
            i--;
        }

        // Add current partial product row into running total accumulator
        addition(&res1_head, &res1_tail, res2_head, res2_tail, res2_head, res2_tail); 
        dl_delete_list(&res1_head, &res1_tail); // Delete temporary partial row list
        
        curr1 = *tail1; // Reset pointer to tail of first operand for next pass
        curr2 = curr2->prev_node; // Move to next multiplier digit
        shift_count++;
    }

    // Clean up any leading zeros in result
    Dlist *dummy_h = NULL, *dummy_t = NULL;
    remove_zeroes(res2_head, res2_tail, &dummy_h, &dummy_t);

    return SUCCESS;
}

/* Function to completely delete and free an entire doubly linked list */
int dl_delete_list(Dlist **head, Dlist **tail)
{
    if ((*head) == NULL || (*tail) == NULL)
        return FAILURE;
        
    Dlist *temp = *head;
    if ((*head) == (*tail))
    {
        *head = NULL;
        *tail = NULL;
        free(temp);
        return SUCCESS;
    }
    while ((*head) != NULL)
    {
        *head = temp->next_node;
        free(temp);
        temp = *head;
    }
    *tail = NULL;
    return SUCCESS;
}

/* Function to perform integer division using repeated subtraction approach */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_head, Dlist **res_tail)
{
    int cmp_status = compare(head1, tail1, head2, tail2);
    
    Dlist *Count_head = NULL;
    Dlist *Count_tail = NULL;
    dl_insert_first(&Count_head, &Count_tail, 0); // Initialize quotient count to 0

    Dlist *one_head = NULL;
    Dlist *one_tail = NULL;
    dl_insert_first(&one_head, &one_tail, 1); // Constant value 1 used for incrementing quotient

    if (cmp_status == 1)
    {
        // Repeatedly subtract divisor from dividend until dividend becomes smaller than divisor
        while (compare(head1, tail1, head2, tail2) != 2)
        {
            subtraction(head1, tail1, head2, tail2, head1, tail1);
            addition(&Count_head, &Count_tail, &one_head, &one_tail, &Count_head, &Count_tail);
        }
        *res_head = Count_head;
        *res_tail = Count_tail;
        return SUCCESS;
    }
    else if (cmp_status == 0)
    {
        dl_insert_first(res_head, res_tail, 1); // If dividend equals divisor, division result is 1
        return SUCCESS;
    }
    else
    {
        dl_insert_first(res_head, res_tail, 0); // If dividend is smaller than divisor, result is 0
        return SUCCESS;
    }
}

/* Function to remove leading unnecessary zeroes from operand lists */
void remove_zeroes(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    if (head1 && *head1)
    {
        Dlist *curr1 = *head1;
        while ((curr1 != NULL) && (curr1->digit_val == 0) && (curr1->next_node != NULL))
        {
            dl_delete_first(head1, tail1);
            curr1 = *head1;
        }
    }
    if (head2 && *head2)
    {
        Dlist *curr2 = *head2;
        while ((curr2 != NULL) && (curr2->digit_val == 0) && (curr2->next_node != NULL))
        {
            dl_delete_first(head2, tail2);
            curr2 = *head2;
        }
    }
}

/* Function to validate command-line arguments and ensure correct number formats */
int validate_args(char *argv[])
{
    int i = 0;
    // Allow optional leading positive (+) or negative (-) sign character for operand 1
    if (argv[1][0] == '-' || argv[1][0] == '+')
        i = 1;

    // Check character by character to confirm all elements in first operand are numeric digits
    while (argv[1][i])
    {
        if (isdigit(argv[1][i]) == 0)
        {
            return FAILURE; // Return failure if non-digit character is found
        }
        i++;
    }
    
    i = 0;
    // Allow optional leading positive (+) or negative (-) sign character for operand 2
    if (argv[3][0] == '-' || argv[3][0] == '+')
    {
        i = 1;
    }

    // Check character by character to confirm all elements in second operand are numeric digits
    while (argv[3][i])
    {
        if (isdigit(argv[3][i]) == 0)
        {
            return FAILURE; // Return failure if non-digit character is found
        }
        i++;
    }
    
    // Validate that the operator argument matches one of the permitted symbols (+, -, x, /)
    if ((strcmp(argv[2], "+") != 0) && (strcmp(argv[2], "-") != 0) && (strcmp(argv[2], "x") != 0) && (strcmp(argv[2], "/") != 0))
    {
        return FAILURE;
    }
    printf("Arguments validated successfully\n\n");
    return SUCCESS; // Return success status
}

/* Function to convert a string number into a doubly linked list node structure */
int convert(char *str, Dlist **head1, Dlist **tail1)
{
    int i = 0;
    // Skip optional sign character at index 0 if present
    if (str[0] == '-' || str[0] == '+')
    {
        i = 1;
    }
    // Loop through each character of the numeric string until null terminator
    while (str[i] != '\0')
    {
        int num = str[i] - '0';             // Convert character representation to integer digit value
        dl_insert_last(head1, tail1, num);  // Insert the parsed digit at the tail of the list
        i++;
    }
    return SUCCESS;
}

/* Function to insert a new node with data at the tail (end) of a doubly linked list */
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = malloc(sizeof(Dlist)); // Allocate memory block for the new node
    if (new_node == NULL)
    {
        return FAILURE; // Return failure if heap memory allocation fails
    }
    new_node->digit_val = data;
    new_node->next_node = NULL;
    new_node->prev_node = NULL;
    
    // If list is currently empty, set both head and tail to point to the new node
    if ((*head) == NULL || (*tail) == NULL)
    {
        *head = new_node;
        *tail = new_node;
        return SUCCESS;
    }
    else // Otherwise, link new node at the end and update tail pointer
    {
        new_node->prev_node = *tail;
        (*tail)->next_node = new_node;
        *tail = new_node;
        return SUCCESS;
    }
    return FAILURE;
}

/* Function to insert a new node with data at the head (beginning) of a doubly linked list */
int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = malloc(sizeof(Dlist)); // Allocate memory block for the new node
    if (new_node == NULL)
    {
        return FAILURE;
    }
    new_node->digit_val = data;
    new_node->next_node = NULL;
    new_node->prev_node = NULL;
    
    // If list is empty, set both head and tail to the new node
    if ((*head) == NULL || (*tail) == NULL)
    {
        *head = new_node;
        *tail = new_node;
        return SUCCESS;
    }
    else // Otherwise, insert at the front and update head pointer
    {
        new_node->next_node = *head;
        (*head)->prev_node = new_node;
        *head = new_node;
        return SUCCESS;
    }
    return FAILURE;
}

/* Function to traverse and print all numerical digits stored in the doubly linked list */
void print_list(Dlist *head)
{
    // If the list pointer is null, output 0
    if (head == NULL)
    {
        printf("0\n");
    }
    else
    {
        // Traverse forward through the list nodes and print each digit character
        while (head)
        {
            printf("%d", head->digit_val);
            head = head->next_node;
        }
        printf("\n"); // Print newline character at the end of the printed number sequence
    }
}
