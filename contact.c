#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>
void listContacts(AddressBook *addressBook, int sortCriteria)
{
    printf("\nTotal Contacts: %d\n", addressBook->contactCount);
    if(addressBook->contactCount == 0)
    {
        printf("\nNo Contacts Found!\n");
        return;
    }

    Contact temp[MAX_CONTACTS];

    /* Copy original contacts */
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        temp[i] = addressBook->contacts[i];
    }

    /* Insertion sort */
    for(int i = 1; i < addressBook->contactCount; i++)
    {
        Contact key = temp[i];
        int j = i - 1;
        int cmp;

        while(j >= 0)
        {
            if(sortCriteria == 1)
            {
                cmp = strcmp(temp[j].name, key.name);
            }
            else if(sortCriteria == 2)
            {
                cmp = strcmp(temp[j].phone, key.phone);
            }
            else if(sortCriteria == 3)
            {
                cmp = strcmp(temp[j].email, key.email);
            }
            else
            {
                printf("Invalid sort choice\n");
                return;
            }

            if(cmp > 0)
            {
                temp[j + 1] = temp[j];
                j--;
            }
            else
            {
                break;
            }
        }

        temp[j + 1] = key;
    }

    /* Display sorted temporary array */
    printf("\n+-----+--------------------+---------------+------------------------------+\n");
    printf("| %-3s | %-18s | %-13s | %-28s |\n",
           "S.No", "Name", "Phone", "Email");
    printf("+-----+--------------------+---------------+------------------------------+\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-3d | %-18s | %-13s | %-28s |\n",
               i + 1,
               temp[i].name,
               temp[i].phone,
               temp[i].email);
    }

    printf("+-----+--------------------+---------------+------------------------------+\n");
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    ///populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is Full\n");
        return;
    }

    /*-------------------- Name Validation --------------------*/
    while(1)
    {
        int valid = 1;

        printf("\nEnter Name : ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].name);

        for(int i = 0; addressBook->contacts[addressBook->contactCount].name[i] != '\0'; i++)
        {
            if(!isalpha(addressBook->contacts[addressBook->contactCount].name[i]))
            {
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            printf("Valid Name\n");
            break;
        }

        printf("Invalid Name\n");
    }

    /*-------------------- Phone Validation --------------------*/
    while(1)
    {
        int valid = 1;

        printf("\nEnter Phone Number : ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].phone);

        if(strlen(addressBook->contacts[addressBook->contactCount].phone) != 10)
        {
            printf("Phone number should contain exactly 10 digits\n");
            continue;
        }

        for(int i = 0; addressBook->contacts[addressBook->contactCount].phone[i] != '\0'; i++)
        {
            if(!isdigit(addressBook->contacts[addressBook->contactCount].phone[i]))
            {
                valid = 0;
                break;
            }
        }

        if(!valid)
        {
            printf("Phone number should contain only digits\n");
            continue;
        }

        if(addressBook->contacts[addressBook->contactCount].phone[0] < '6' || addressBook->contacts[addressBook->contactCount].phone[0] > '9')
        {
            printf("Phone number should start with 6,7,8 or 9\n");
            continue;
        }

        valid = 1;

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[addressBook->contactCount].phone) == 0)
            {
                valid = 0;
                break;
            }
        }

        if(!valid)
        {
            printf("Phone number already exists\n");
            continue;
        }

        printf("Valid Phone Number\n");
        break;
    }

    /*-------------------- Email Validation --------------------*/
    while(1)
    {
        int at = -1;
        int dot = -1;
        int count = 0;
        int duplicate = 0;

        printf("\nEnter Email : ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].email);

        char *email = addressBook->contacts[addressBook->contactCount].email;

        for(int i = 0; email[i] != '\0'; i++)
        {
            if(email[i] == '@')
            {
                at = i;
                count++;
            }

            if(email[i] == '.')
            {
                dot = i;
            }

            if(email[i] == '.' && email[i + 1] == '.')
            {
                printf("Email should not contain consecutive dots\n");
                duplicate = -1;
                break;
            }
        }

        if(duplicate == -1)
            continue;

        if(count != 1)
        {
            printf("Email should contain exactly one @\n");
            continue;
        }

        if(at == 0)
        {
            printf("@ should not be the first character\n");
            continue;
        }

        if(at == strlen(email) - 1)
        {
            printf("@ should not be the last character\n");
            continue;
        }

        if(dot == -1)
        {
            printf("Missing '.' in email\n");
            continue;
        }

        if(dot < at)
        {
            printf("'.' should come after '@'\n");
            continue;
        }

        if(at + 1 >= dot)
        {
            printf("Domain name is missing\n");
            continue;
        }

        if(dot == strlen(email) - 1)
        {
            printf("'.' should not be the last character\n");
            continue;
        }

        if(strlen(email) - dot - 1 < 2)
        {
            printf("Domain extension should contain at least 2 characters\n");
            continue;
        }

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(email, addressBook->contacts[i].email) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if(duplicate)
        {
            printf("Email already exists\n");
            continue;
        }

        printf("Valid Email\n");
        break;
    }

    addressBook->contactCount++;

    printf("\nContact Added Successfully\n");
}

void searchContact(AddressBook *addressBook) 
{
    printf("\nTotal Contacts: %d\n", addressBook->contactCount);
    /* Define the logic for search */
    int choice;
    char search[50];
    int found = 0;
    printf("********************************\n");
    printf("         Search Contact         \n");
    printf("1.Name\n");
    printf("2.Phone Number\n");
    printf("3.Email id\n");
    printf("Enter your choice : ");
    scanf("%d", &choice);
    getchar(); // Consume the newline character left by scanf
    switch (choice)
    {
        case 1 :
            printf("Enter Name : ");
            fgets(search, sizeof(search), stdin);
            search[strcspn(search, "\n")] = '\0';
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name, search) == 0)
                {
                    printf("\n+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", "Name", "Phone", "Email");
                    printf("+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    printf("+---------------------------------------------------------------+\n");
                    found = 1;
                    break;
                }
            }
            break;
        case 2 :
            printf("Enter Phone Number : ");
            fgets(search, sizeof(search), stdin);
            search[strcspn(search, "\n")] = '\0';
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, search) == 0)
                {
                    printf("\n+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", "Name", "Phone", "Email");
                    printf("+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    printf("+---------------------------------------------------------------+\n");
                    found = 1;
                    break;
                }
            }
            break;
        case 3:
            printf("\nEnter Email : ");
            fgets(search, sizeof(search), stdin);
            search[strcspn(search, "\n")] = '\0';
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, search) == 0)
                {
                    printf("\n+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", "Name", "Phone", "Email");
                    printf("+---------------------------------------------------------------+\n");
                    printf("| %-15s | %-10s | %-25s |\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    printf("+---------------------------------------------------------------+\n");
                    found = 1;
                    break;
                }
            }
            break;
        default:
            printf("Invalid choice\n");
            break;
    }
    if(!found)
    {
        printf("\nContact Not Found\n");
    }
}

void editContact(AddressBook *addressBook)
{
    printf("\nTotal Contacts: %d\n", addressBook->contactCount);
    int choice;
    int index = -1;
    char search[100];

    printf("\n************************************\n");
    printf("          EDIT CONTACT\n");
    printf("************************************\n");

    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");
    printf("Enter your choice : ");
    scanf("%d", &choice);
    getchar();

    printf("Enter search value : ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';

    /* -------- FIND CONTACT -------- */

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(choice == 1 &&
           strcmp(addressBook->contacts[i].name, search) == 0)
        {
            index = i;
            break;
        }

        if(choice == 2 &&
           strcmp(addressBook->contacts[i].phone, search) == 0)
        {
            index = i;
            break;
        }

        if(choice == 3 &&
           strcmp(addressBook->contacts[i].email, search) == 0)
        {
            index = i;
            break;
        }
    }

    if(index == -1)
    {
        printf("\nContact not found\n");
        return;
    }

    /* -------- DISPLAY CONTACT -------- */

    printf("\nContact Found\n");
    printf("-------------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);
    printf("-------------------------------\n");

    /* -------- CHOOSE FIELD -------- */

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice : ");
    scanf("%d", &choice);
    getchar();

    /* -------- EDIT NAME -------- */

    if(choice == 1)
    {
        while(1)
        {
            int valid = 1;

            printf("Enter new name : ");
            scanf("%s", addressBook->contacts[index].name);

            for(int i = 0;
                addressBook->contacts[index].name[i] != '\0';
                i++)
            {
                if(!isalpha(addressBook->contacts[index].name[i]))
                {
                    valid = 0;
                    break;
                }
            }

            if(valid)
                break;

            printf("Invalid name\n");
        }
    }

    /* -------- EDIT PHONE -------- */

    else if(choice == 2)
    {
        while(1)
        {
            int valid = 1;

            printf("Enter new phone number : ");
            scanf("%s", addressBook->contacts[index].phone);

            if(strlen(addressBook->contacts[index].phone) != 10)
            {
                printf("Phone number must contain 10 digits\n");
                continue;
            }

            for(int i = 0;
                addressBook->contacts[index].phone[i] != '\0';
                i++)
            {
                if(!isdigit(addressBook->contacts[index].phone[i]))
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                printf("Phone number should contain only digits\n");
                continue;
            }

            if(addressBook->contacts[index].phone[0] < '6' ||
               addressBook->contacts[index].phone[0] > '9')
            {
                printf("Phone number should start with 6, 7, 8 or 9\n");
                continue;
            }

            /* Check duplicate phone number */

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(i != index &&
                   strcmp(addressBook->contacts[i].phone,
                          addressBook->contacts[index].phone) == 0)
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                printf("Phone number already exists\n");
                continue;
            }

            break;
        }
    }

    /* -------- EDIT EMAIL -------- */

    else if(choice == 3)
    {
        while(1)
        {
            int at = -1;
            int dot = -1;
            int count = 0;
            int valid = 1;

            printf("Enter new email : ");
            scanf("%s", addressBook->contacts[index].email);

            char *email = addressBook->contacts[index].email;

            for(int i = 0; email[i] != '\0'; i++)
            {
                if(email[i] == '@')
                {
                    at = i;
                    count++;
                }

                if(email[i] == '.')
                {
                    dot = i;
                }
            }

            if(count != 1)
            {
                printf("Email should contain exactly one @\n");
                continue;
            }

            if(at == 0)
            {
                printf("@ should not be the first character\n");
                continue;
            }

            if(dot == -1)
            {
                printf("Missing '.' in email\n");
                continue;
            }

            if(dot < at)
            {
                printf("'.' should come after '@'\n");
                continue;
            }

            if(at + 1 >= dot)
            {
                printf("Domain name is missing\n");
                continue;
            }

            if(dot == strlen(email) - 1)
            {
                printf("'.' should not be the last character\n");
                continue;
            }

            /* Check duplicate email */

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(i != index &&
                   strcmp(addressBook->contacts[i].email,
                          email) == 0)
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                printf("Email already exists\n");
                continue;
            }

            break;
        }
    }

    else
    {
        printf("Invalid choice\n");
        return;
    }

    printf("\nContact updated successfully!\n");
}

void deleteContact(AddressBook *addressBook)
{
    int choice;
    int index = -1;
    char search[100];
    printf("\nTotal Contacts: %d\n", addressBook->contactCount);
    printf("\n************************************\n");
    printf("          DELETE CONTACT\n");
    printf("************************************\n");

    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");
    printf("Enter your choice : ");
    scanf("%d", &choice);
    getchar();

    printf("Enter search value : ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';

    /* -------- FIND CONTACT -------- */

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(choice == 1 &&
           strcmp(addressBook->contacts[i].name, search) == 0)
        {
            index = i;
            break;
        }

        if(choice == 2 &&
           strcmp(addressBook->contacts[i].phone, search) == 0)
        {
            index = i;
            break;
        }

        if(choice == 3 &&
           strcmp(addressBook->contacts[i].email, search) == 0)
        {
            index = i;
            break;
        }
    }

    /* -------- CONTACT NOT FOUND -------- */

    if(index == -1)
    {
        printf("\nContact not found\n");
        return;
    }

    /* -------- DISPLAY CONTACT -------- */

    printf("\nContact Found\n");
    printf("-------------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);
    printf("-------------------------------\n");

    /* -------- CONFIRM DELETE -------- */

    char confirm;
    printf("Do you want to delete this contact? (y/n): ");
    scanf(" %c", &confirm);

    if(confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled\n");
        return;
    }
    /* -------- SHIFT CONTACTS -------- */
    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    /* -------- DECREASE COUNT -------- */
    addressBook->contactCount--;

    printf("\nContact deleted successfully!\n");
}