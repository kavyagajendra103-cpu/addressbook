#include <stdio.h>
#include "file.h"
#include<stdlib.h>

//function to save contact
void saveContactsToFile(AddressBook *addressBook) {
    //opening the file in write mode if fptr returns null means file is not open
    FILE *fptr = fopen("contacts.txt","w");
    if (fptr == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
//writing inside the file
	fprintf(fptr, "%d\n",addressBook->contactCount);
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
	}
    //closing the file
	fclose(fptr);
  
}

//function to load contact
void loadContactsFromFile(AddressBook *addressBook) {
    //opening the file in raed mode if fptr returns null means file is not open
    FILE *fptr = fopen("contacts.txt","r");
    if (fptr == NULL) {
        printf("Error opening file\n");
        addressBook->contactCount = 0;
        return;
    }
//reading from the file
	fscanf(fptr, "%d\n",&addressBook->contactCount);
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		fscanf(fptr, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
	}
    //closing the file
	fclose(fptr);
}
