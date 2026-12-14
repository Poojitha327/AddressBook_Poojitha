#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{

    printf("\n------------------------------------------------------------\n");
    printf("%-5s %-6s %-15s %-15s %-20s\n", "Index", "S.No", "Name", "Phone", "Email");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-6d %-15s %-15s %-20s\n",             
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("------------------------------------------------------------\n");
}




void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    printf("Enter name: ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    char phone[50];
    int Valid, Duplicate, i, j;
    do
    {
        Valid = 1;
        Duplicate = 0;

        printf("Enter number: ");
        scanf(" %s", phone);

        
        if (strlen(phone) != 10)
        {
            printf("Error: Phone number must be exactly 10 digits!\n");
            Valid = 0;
        }
        else
        {
        
            for (i = 0; phone[i] != '\0'; i++)
            {
                if (phone[i] < '0' || phone[i] > '9')
                {
                    printf("Error: Phone number must contain only digits!\n");
                    Valid = 0;
                    break;
                }
            }

            
            if (Valid && (phone[0] < '6' || phone[0] > '9'))
            {
                printf("Error: Phone number must start with 6, 7, 8 or 9!\n");
                Valid = 0;
            }
        }
        if (Valid)
        {
            for (j = 0; j < addressBook->contactCount; j++)
            {
                if (strcmp(phone, addressBook->contacts[j].phone) == 0)
                {
                    printf("Error: Phone number already exists! Enter a different number.\n");
                    Duplicate = 1;
                    break;
                }
            }
        }

    } while (Valid == 0 || Duplicate == 1);

    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    
    char email[50];  
    int atCount = 0;
    int atPos = -1;

    do
    {
        Valid = 1;
        Duplicate = 0;
        atCount = 0;
        atPos = -1;

        printf("Enter email: ");
        scanf(" %s", email);
        int len = strlen(email);

        
        if (email[0] == '_' || (email[0] >= '0' && email[0] <= '9'))
        {
            printf("Error: Email cannot start with _  or numbers! Enter again\n");
            Valid = 0;
        }
        else
        {
            for (i = 0; email[i] != '\0'; i++)
            {
                if (email[i] == '@')
                {
                    atCount++;
                    atPos = i;
                }
            }
            if (atCount != 1)
            {
                printf("Error: Email must contain exactly one @!\n");
                Valid = 0;
            }
            else if (len < 4 || strcmp(email + len - 4, ".com") != 0)
            {
                printf("Error: Email must end with .com!\n");
                Valid = 0;
            }
            else if ((len - 4) - atPos - 1 < 1) 
            {
               printf("Error: Between @ and .com there must be at least 1 character!\n");
               Valid = 0;
            }
        }

        if (Valid)
        {
            for (j = 0; j < addressBook->contactCount; j++)
            {
                if (strcmp(email, addressBook->contacts[j].email) == 0)
                {
                    printf("Error: Email already exists! Enter a different email.\n");
                    Duplicate = 1;
                    break;
                }
            }
        }

    } while (Valid == 0 || Duplicate == 1); 
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);


(addressBook->contactCount)++;


    
}

int searchContact(AddressBook *addressBook) 


{
    char searchName[50];
    int matches[100];
    int matchCount = 0;
    int i, select;

    printf("Enter name to search: ");
    scanf(" %[^\n]", searchName);

    
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strstr(addressBook->contacts[i].name, searchName) != NULL)
        {
            matches[matchCount] = i;
            matchCount++;
        }
    }

    if (matchCount == 0)
    {
        printf("No contact found\n");
        return -1; 
    }

    
    printf("\n------------------------------------------------------------\n");
    printf("%-6s %-15s %-15s %-20s\n", "S.No", "Name", "Phone", "Email");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < matchCount; i++)
    {
        int realIndex = matches[i];
        printf("%-6d %-15s %-15s %-20s\n",
               i + 1,
               addressBook->contacts[realIndex].name,
               addressBook->contacts[realIndex].phone,
               addressBook->contacts[realIndex].email);
    }
    printf("------------------------------------------------------------\n");

    printf("Enter S.No to select: ");
    scanf("%d", &select);

    if (select < 1 || select > matchCount)
    {
        printf("Invalid selection\n");
        return -1;
    }

    return matches[select - 1]; 
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    void deleteContact(AddressBook *addressBook)
{

    int deleteIndex = searchContact(addressBook);

    if (deleteIndex == -1)
    {
        return;
    }

    
    for (int i = deleteIndex; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--; 
    printf("Contact deleted successfully!\n");
}

   
}
