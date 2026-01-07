/*
Name		: Kavya G
Date		: 02/05/2025
Description	: The Address Book Project is a C based application that allows user to add, search, edit and delete contact details.
*/
#include <stdio.h>
#include "contact.h"

int main() {
	int choice;
	AddressBook addressBook; 
	initialize(&addressBook); // Initialize the address book

	do {
		//printing the choices
		printf("\nAddress Book Menu:\n");
		printf("1. Create contact\n");
		printf("2. Search contact\n");
		printf("3. Edit contact\n");
		printf("4. Delete contact\n");
		printf("5. List all contacts\n");
		printf("6. Save contacts\n");		
		printf("7. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);

		switch (choice) {
			case 1:
			//calling create function
				createContact(&addressBook);
				break;
			case 2:
			//displaying as entered into search and then calling search function
				printf("\n------------------------------------------------------------------------------\n");
				printf("                           ENTERED INTO SEARCH CONTACT\n");
				printf("------------------------------------------------------------------------------\n");
				searchContact(&addressBook);
				break;
			case 3:
			//displaying as entered into edit and then calling edit function
				printf("\n------------------------------------------------------------------------------\n");
				printf("                           ENTERED INTO EDIT CONTACT\n");
				printf("------------------------------------------------------------------------------\n");
				editContact(&addressBook);
				break;
			case 4:
			//displaying as entered into delete and then calling Delete function
				printf("\n------------------------------------------------------------------------------\n");
				printf("                           ENTERED INTO DELETE CONTACT\n");
				printf("------------------------------------------------------------------------------\n");
				deleteContact(&addressBook);
				break;
			case 5:          
			//displaying as entered into List contact and then calling list function
				printf("\n------------------------------------------------------------------------------\n");
				printf("                           ENTERED INTO LIST CONTACT\n");
				printf("------------------------------------------------------------------------------\n");
				printf("Name\t\tPhone_Number\t\tEmail\n");
			
				listContacts(&addressBook);
				break;
			case 6:
			//displaying save and exiting and then calling save function
				printf("Saving and Exiting...\n");
				saveContactsToFile(&addressBook);
				break;
			default:
				printf("Invalid choice. Please try again.\n");
		}
	} while (choice != 7);

	return 0;
}
