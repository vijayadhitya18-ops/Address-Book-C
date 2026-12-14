#include <stdio.h>
#include "file.h"
#include <string.h>

void saveContactsToFile(AddressBook *addressBook) {
    FILE *file = fopen("contacts.txt", "w");
    if(file == NULL)
    {
        perror("Error opening file for writting");
        return;
    }
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(file, "%s, %s, %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(file);
    printf("Contacts saved to file successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *file;
    file = fopen("contacts.txt", "r");
    if(file == NULL)
    {
        perror("Error opening file for reading");
        return;
    }
    while(fscanf(file, "%49[^,], %19[^,], %49[^\n]\n", addressBook->contacts[addressBook->contactCount].name, addressBook->contacts[addressBook->contactCount].phone, addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
        if(addressBook->contactCount >= MAX_CONTACTS)
        {
            printf("Maximum contact limit reached while loading from file.\n");
            break;
        }
    }
    fclose(file);
    printf("Contacts loaded from file successfully! \n%d Contacts available\n", addressBook->contactCount);
}