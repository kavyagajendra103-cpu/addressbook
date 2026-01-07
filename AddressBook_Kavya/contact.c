#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

static int x = 0;//statix x to retain index value
int flag = 0;

//function to check if email validation
int isValidEmail(const char *email) {
	// Finding the position of @ and .com character
	const char *at = strchr(email, '@');
	const char *dotcom = strstr(email, ".com");

	//if .com or @ is missing then condtion fails
	if (!(at && dotcom && at < dotcom && strlen(dotcom) == 4)) {
		return 0;
	}
	//email should be in lowercase so checking that
	for (int i = 0; email[i]; i++) {
		if (isupper(email[i]) || email[i] == ' ') {
			return 0;
		}
	}
	return 1;
}

//Function defination to edit name
void EditByName(AddressBook *addressBook,int index, char ename[])
{
	//copying new name into addressbook using strcpy
	strcpy(addressBook -> contacts[x].name, ename);
	//adding null at the end of the string
	if(addressBook -> contacts[x].name [strlen(addressBook -> contacts[x].name) - 1] == '\n')
		addressBook -> contacts[x].name [strlen(addressBook -> contacts[x].name) - 1] = '\0';
	//printf("Success\n");
	return;
}

//Function defination to edit number
void EditByNumber(AddressBook *addressBook, char enumber[])
{
	//copying new number into addressbook using strcpy
	strcpy(addressBook -> contacts[x].phone, enumber);
	//adding null at the end of the string
	if(addressBook -> contacts[x].name [strlen(addressBook -> contacts[x].name) - 1] == '\n')
		addressBook -> contacts[x].name [strlen(addressBook -> contacts[x].name) - 1] = '\0';
	//printf("Success\n");
	return;
}

//Function defination to edit email 
void EditByEmail(AddressBook *addressBook, char eemail[])
{
	//copying new email id into addressbook using strcpy
	strcpy(addressBook -> contacts[x].email, eemail);
	//adding null at the end of the string
	if(addressBook -> contacts[x].email [strlen(addressBook -> contacts[x].email) - 1] == '\n')
		addressBook -> contacts[x].email [strlen(addressBook -> contacts[x].email) - 1] = '\0';
	//printf("Success\n");
	return ;
}

//Function to search by name
int SearchByName(AddressBook *addressBook, char sname[],int *matchIndexes)
{
	int matchCount = 0;
	//loop to search into addressbook
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		//if match found then prints it and index value is saved in x and if we have same names then using array of pointers saving the index value
		if(strstr(addressBook -> contacts[i].name, sname) != NULL)
		{
			x = i;
			matchIndexes[matchCount] = i;
			printf("\n------------------------------------------------------------------------------\n");
			printf("\n%d. %s \t %s \t %s \t\n",matchCount + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
			printf("------------------------------------------------------------------------------\n");
			matchCount++;

		}
	}	
	//if match not found condtion fails
	if(matchCount == 0)
		printf("Contact Not Found\n");	

	return matchCount;	
}

//function to search number
int SearchByNumber(AddressBook *addressBook, char number[])
{
	//loop to search contact and print it
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		if(strstr(addressBook -> contacts[i].phone, number) != NULL)
		{
			x = i;
			printf("\n----------------------------------------------------------------------------------\n");
			printf("%s \t %s \t %s \t\n",addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
			printf("----------------------------------------------------------------------------------\n");
			flag = 1;
			return x;
		}
	}
	if(!flag)//not found 
		printf("Contact Not Found\n");

	return -1;
}

//function to search by email id
int SearchByEmail(AddressBook *addressBook, char semail[])
{
	//loop to search contact and print it
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		if(strcmp(addressBook -> contacts[i].email, semail) == 0)
		{
			x = i;
			printf("\n--------------------------------------------------------------------------------------\n");
			printf("%s \t %s \t %s \t\n",addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
			printf("--------------------------------------------------------------------------------------\n");
			flag = 1;
			return x;
		}
	}
	if(!flag)//not found
		printf("Contact Not Found\n");
	return -1;
}

//to print all the contacts list contacts is defined
void listContacts(AddressBook *addressBook) 
{
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		printf("%-20s %-15s %-30s\n",addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
	}
	// Sort contacts based on the chosen criteria

}

//Function to load the contact like updating the contact
void initialize(AddressBook *addressBook) {
	addressBook->contactCount = 0;
	populateAddressBook(addressBook);

	// Load contacts from file during initialization (After files)
	loadContactsFromFile(addressBook);
}

//function to save the contact
void saveAndExit(AddressBook *addressBook) {
	saveContactsToFile(addressBook); // Save contacts to file
	exit(EXIT_SUCCESS); // Exit the program
}

//function to create contact
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
	Contact newContact;
	//loop running until new line
	while (getchar() != '\n');
name :
	printf("Enter the name : ");
	//reading new name and adding null at end of string
	fgets(newContact.name, sizeof(newContact.name), stdin);
	if(newContact.name[strlen(newContact.name) - 1] == '\n')  
		newContact.name[strlen(newContact.name) - 1] = '\0';
	//checking if user entering only alphabets
	for(int i = 0; newContact.name[i]; i++) {
		if(!isalpha(newContact.name[i]) && newContact.name[i] != ' ') {
			printf("Invalid name. Please use alphabets only.\n");
			goto name;
		}
	}
	//checking if first letter is capital
	if (newContact.name[0] >= 'A' && newContact.name[0] <= 'Z')
		flag = 1;
	else
		flag = 0;
	if(!flag)
	{
		printf("Name should be started with capital letter\n");
		goto name;
	}

retry1:
	//reading new phone number 
	printf("Enter the Ph no.: ");
	fgets(newContact.phone, sizeof(newContact.phone), stdin);
	if (newContact.phone[strlen(newContact.phone) - 1] == '\n')  
		newContact.phone[strlen(newContact.phone) - 1] = '\0';
	//checking if only digits are entered
	for(int i = 0; newContact.phone[i]; i++) {
		if(!isdigit(newContact.phone[i]) && newContact.phone[i] != ' ') {
			printf("Invalid Number. Please use digits only.\n");
			goto retry1;
		}
		else if(strlen(newContact.phone) != 10)
		{
			printf("Please Enter valid number\n");
			goto retry1;
		}
	}
	//number should not be same for other so checking it here
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		if(strcmp(addressBook -> contacts[i].phone, newContact.phone) == 0)
		{
			printf("Already exist!\n");
			goto retry1;
			return;
		}

	}

retry2:
	//reading new email id from user 
	printf("Enter the email: ");
	fgets(newContact.email, sizeof(newContact.email), stdin);
	if (newContact.email[strlen(newContact.email) - 1] == '\n')  
		newContact.email[strlen(newContact.email) - 1] = '\0';
	//calling the function isvalidEmail
	if (!isValidEmail(newContact.email)) {
		printf("Invalid email. Must be lowercase, contain '@' and end with '.com'\n");
		goto retry2;
	}

	//Email also should not be similar
	for(int i = 0; i < addressBook -> contactCount; i++)
	{
		if(strcmp(addressBook -> contacts[i].email, newContact.email) == 0)
		{
			printf("Already exist!\n");
			goto retry2;
			return;
		}
	}
	//updating in addressbook and saving it
	addressBook->contacts[addressBook->contactCount] = newContact;
	addressBook->contactCount++;
	saveContactsToFile(addressBook);
}

//function to search contact
void searchContact(AddressBook *addressBook) 
{
	/* Define the logic for search */
	int schoice;
	char input[50];
	int matchIndexes[10];
	//giving choice search by name number or email
	do{
		printf("Search By:\n1. Name\n2. Phonenumber\n3. Email\n");
		printf("Enter your choice:");
		scanf("%d",&schoice);
		getchar();
		switch (schoice){
			case 1:
				//if choice is 1 then reading the name and calling searchbyname function
sname:
				printf("Enter the name of your choice : ");
				fgets(input, sizeof(input), stdin);
				if(input[strlen(input) - 1] == '\n')  
					input[strlen(input) - 1] = '\0';
				for (int i = 0; input[i]; i++)
				{
					if (!isalpha(input[i]) && input[i] != ' ')
					{
						printf("Invalid name. Please use alphabets only.\n");
						goto sname;
					}
				}
				SearchByName(addressBook, input, matchIndexes);
				return ;
				break;
			case 2:
				//if choice is 2 then reading the name and calling searchbynumber function
snum :
				printf("Enter the phone number of your choice : ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')  
					input[strlen(input) - 1] = '\0'; 
				for(int i = 0; input[i]; i++) {
					//validating 
					if(!isdigit(input[i]) && input[i] != ' ') {
						printf("Invalid Number. Please use digits only.\n");
						goto snum;//if number is invalid asking again to enter number
					}
					else if(strlen(input) != 10)
					{
						printf("Please Enter valid number\n");
						goto snum;//if number is invalid asking again to enter number
					}
				}
				SearchByNumber(addressBook, input);
				return ;
				break;
			case 3:
				//if choice is 3 then reading the name and calling searchbyemail functiom
sEmail :
				printf("Enter the Email of your choice : ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')  
					input[strlen(input) - 1] = '\0'; 
				if (!isValidEmail(input)) {//validating the email
					printf("Invalid email. Must be lowercase, contain '@' and end with '.com'\n");
					goto sEmail;
				}
				SearchByEmail(addressBook, input);
				return ;
				break;
			default:
				printf("Invalid choice!\n");
		}	
	}while(schoice != 3);
}

//Function to edit contact
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
	int echoice, matchCount, selectedIndex = -1;
	char input[50];
	int matchIndexes[100];

	do
	{
		//asking user to what they want edit name phone number or email 
		printf("\nYou want to edit : ");
		printf("\n1.Name\n2.Phone Number\n3.Email\n");
		scanf("%d",&echoice);
		getchar();
		switch(echoice){
			case 1:
				//if choice 1 then reading the input and validating it like is alphabet
				printf("Enter the name : ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')  
					input[strlen(input) - 1] = '\0';
				for(int i = 0; input[i]; i++) {
					if(!isalpha(input[i]) && input[i] != ' ') {
						printf("Invalid name. Please use alphabets only.\n");

					}
				}

				//if there similar names index values are collected in matchcount
				matchCount = SearchByName(addressBook, input, matchIndexes);
				if (matchCount == 0)
					return;

				if (matchCount == 1) {
					selectedIndex = matchIndexes[0];
				} else {
					//if multiple names are there again asking which they want toedit
					int choice;
					printf("\nEnter the position you want to edit: ");
					scanf("%d", &choice);
					getchar(); 

					if (choice < 1 || choice > matchCount) {
						printf("Invalid choice!\n");
						return;
					}
					x = matchIndexes[choice - 1];
				}
				int editChoice;
				//edting the name
				printf("\nWhat do you want to edit?\n");
				printf("1. Name\n2. Phone Number\n3. Email\n");
				scanf("%d", &editChoice);
				getchar(); 

				if(editChoice == 1) {
					char newName[50];
					printf("Enter the new name : ");
					fgets(newName, sizeof(newName), stdin);
					if (newName[strlen(newName) - 1] == '\n')
						newName[strlen(newName) - 1] = '\0';

					for (int i = 0; newName[i]; i++)
					{
						if (!isalpha(newName[i]) && newName[i] != ' ')
						{
							printf("Invalid new name. Please use alphabets only.\n");
							return;
						}
					}

					EditByName(addressBook, x, newName);
					return ;
				}
				else if(editChoice == 2){
					goto num;
				}
				else if(editChoice == 3)
				{
					goto Email ;
				}
				else
				{
					printf("Invalid Choice!\n");
					return;
				}
				break;

			case 2:
num :
				{
					//edting the phone number
					printf("Enter the number : ");
					fgets(input, sizeof(input), stdin);
					if(strcmp(addressBook -> contacts[x].phone, input) != 0)
					{
						if (input[strlen(input) - 1] == '\n')  
							input[strlen(input) - 1] = '\0';
						for(int i = 0; input[i]; i++) {
							//validating 
							if(!isdigit(input[i]) && input[i] != ' ') {
								printf("Invalid Number. Please use digits only.\n");
								goto num;//if number is invalid asking again to enter number
							}
							else if(strlen(input) != 10)
							{
								printf("Please Enter valid number\n");
								goto num;//if number is invalid asking again to enter number
							}
						}
						EditByNumber(addressBook, input);
						return;
					}
					printf("Already Exist\n");
					return ;

					break;
				}
			case 3:
Email:
				{
					//edting email
					printf("Enter the email : ");
					fgets(input, sizeof(input), stdin);
					if (input[strlen(input) - 1] == '\n')  
						input[strlen(input) - 1] = '\0';
					if (!isValidEmail(input)) {//validating the email
						printf("Invalid email. Must be lowercase, contain '@' and end with '.com'\n");
						goto Email;
					}
					else if (strcmp(addressBook->contacts[x].email, input) != 0) {
						EditByEmail(addressBook, input);
					} else {
						printf("Already Exists\n");
					}
					return;
					break;
				}
			default:
				printf("Invalid Choice");
				break;

		}

	} while (echoice != 4);

}

//function to delete contact
void deleteContact(AddressBook *addressBook)
{
	int dchoice, matchCount = 0, selectedIndex = -1;
	char input[50];
	int matchIndexes[100];
	char ch;

	do
	{
		//asking how they want delete by name or number or email
		printf("\nYou want to delete by:\n");
		printf("1. Name\n2. Phone Number\n3. Email\n");
		printf("Enter your choice: ");
		scanf("%d", &dchoice);
		getchar(); 

		switch (dchoice)
		{
			case 1:
				//if similar names are there same like edit function giving again option to which they want to delete
				printf("Enter the name: ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')
					input[strlen(input) - 1] = '\0';

				for (int i = 0; input[i]; i++)
				{
					if (!isalpha(input[i]) && input[i] != ' ')
					{
						printf("Invalid name. Please use alphabets only.\n");
						return;
					}
				}

				//calling searchbyname function
				matchCount = SearchByName(addressBook, input, matchIndexes);

				if (matchCount == 0)
				{
					printf("No matching contact found.\n");
					return;
				}
				int choice;
				printf("\nEnter the position number to delete: ");
				scanf("%d", &choice);
				getchar();

				if (choice < 1 || choice > matchCount)
				{
					printf("Invalid selection.\n");
					return;
				}

				selectedIndex = matchIndexes[choice - 1];
				break;

			case 2:
				//search phone number and delete it
phone_search:
				printf("Enter the phone number: ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')
					input[strlen(input) - 1] = '\0';

				for (int i = 0; input[i]; i++)
				{
					if (!isdigit(input[i]))
					{
						printf("Invalid number. Please use digits only.\n");
						goto phone_search;
					}
				}
				if (strlen(input) != 10)
				{
					printf("Phone number must be 10 digits.\n");
					goto phone_search;
				}

				selectedIndex = SearchByNumber(addressBook, input);
				if (selectedIndex == -1)
				{
					printf("No matching contact found.\n");
					return;
				}
				break;

			case 3:
				//search email and delete it
email_search:
				printf("Enter the email: ");
				fgets(input, sizeof(input), stdin);
				if (input[strlen(input) - 1] == '\n')
					input[strlen(input) - 1] = '\0';

				if (!isValidEmail(input))
				{
					printf("Invalid email format.\n");
					goto email_search;
				}
				//calling searchbyemail function to search and delete it
				selectedIndex = SearchByEmail(addressBook, input); 
				if (selectedIndex == -1)
				{
					printf("No matching contact found.\n");
					return;
				}
				break;

			default:
				printf("Invalid choice!\n");
				return;
		}

		//confirmation message before deleteing the contact
		printf("Are you sure you want to delete this contact? (y/n): ");
		scanf(" %c", &ch);

		if (ch == 'y' || ch == 'Y')
		{
			for (int i = selectedIndex; i < addressBook->contactCount - 1; i++)
			{
				addressBook->contacts[i] = addressBook->contacts[i + 1];
			}
			addressBook->contactCount--;
			//decrementing the contact count in addressbook

			//calling save function to update the deleted contacts
			saveContactsToFile(addressBook);

			printf("Contact deleted successfully!\n");
		}
		else
		{
			printf("Deletion cancelled.\n");
		}

		return; 

	} while (dchoice != 4);
}
