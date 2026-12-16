#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    printf("\nContact Details:\n");
    printf("%-5s %-20s %-15s %-25s\n","S.No", "Name", "Phone", "Email");
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-25s\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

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
    printf("\nEnter contact details:\n");
    printf("Contact Name: ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    do{
        printf("Contact Phone: ");
        char phone[20];
        scanf(" %[^\n]",phone);
        int valid=1;
        if(strlen(phone)!=10){
            printf("Phone number must contain 10 digits.\n");
            valid=0;
        }
        else if(phone[0]<'6' || phone[0]>'9'){
            printf("Phone number must starts with a digits greater than 5.\n");
            valid=0;
        }
        for(int i=0;i<10;i++){
            if(phone[i]<'0' || phone[i]>'9'){
                printf("Error!Phone number must contains only digits.\n");
                valid=0;
                break;
            }
        }
        if(valid==1){
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(phone,addressBook->contacts[i].phone)==0){
                    printf("Phone number already exists.\n");
                    valid=0;
                    break;
                }
            }
        }
        if(valid==1){
            strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
            break;
        }
    }while(1);

    int i,flag=0;
    int len;
    do{
        flag=0;
        printf("contact email: ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].email);
        len = strlen(addressBook->contacts[addressBook->contactCount].email);
        for(i=0;i<len;i++){
            if(addressBook->contacts[addressBook->contactCount].email[i] == '@')
                flag=1;
        }
        if(flag == 1 && len >13 &&(strcmp(&addressBook->contacts[addressBook->contactCount].email[len-10], "@gmail.com") == 0 ||strcmp(&addressBook->contacts[addressBook->contactCount].email[len-10], "@email.com") == 0)){
            flag = 2;
        }
        if(flag!=2){
            printf("Invalid email!\n");
        }
    }while(flag!=2);
    (addressBook->contactCount)++;
    printf("Contact created successfully🤩!\n");
}

void searchContact(AddressBook *addressBook) 
{
    int option,found=0,sno=1;
    char search[50];
    printf("1.Search by Name\n");
    printf("2.Search by Ph.Num\n");
    printf("Enter your option: ");
    if(scanf("%d", &option) != 1){
        printf("Invalid input! Please enter a number.\n");
        while(getchar() != '\n');
        return;
    }
    if(option==1){
        printf("Enter the name to search: ");
        scanf(" %[^\n]",search);
    }
    else if(option==2){
        printf("Enter the Ph.Num to search: ");
        scanf(" %[^\n]",search);
        if(strlen(search)!=10){
            printf("Invalid Phone number!!Enter 10 digits.\n");
            return;
        }
        for(int i=0;i<10;i++){
            if(search[i]<'0'|| search[i]>'9'){
                printf("Invalid phone number!\n");
                return;
            }
        }
    }
    else{
        printf("Invalid option!\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++){
        if((option == 1 && strstr(addressBook->contacts[i].name, search) != NULL) ||(option == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)){
            if(found==0){
                printf("\nContact Details:\n");
                printf("%-5s %-20s %-15s %-25s\n","S.No","Name","Phone","Email");
            }
            printf("%-5d %-20s %-15s %-25s\n",sno,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            sno++;
            found=1;
        }
    }
    if(found==0){
        printf("Contacts not found!\n");
    }
}

void editContact(AddressBook *addressBook)
{
    int option,found=0,sn=1;
    char search[50];
    printf("1.Edit by Name\n");
    printf("2.Edit by Phone Number\n");
    printf("Enter your option: ");
    if(option==1){
        printf("Enter Name: ");
        scanf(" %[^\n]",search);
    }
    else if(option==2){
        printf("Enter phone number: ");
        scanf(" %[^\n]",search);
    }
    else{
        printf("Invalid option!\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++){
        if((option == 1 && strstr(addressBook->contacts[i].name, search) != NULL) ||(option == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)){
            if(found==0){
                printf("\nContact Details:\n");
                printf("%-5s %-20s %-15s %-25s\n","S.No","Name","Phone","Email");
            }
            printf("%-5d %-20s %-15s %-25s\n",sn,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            sn++;
            found=1;
        }
    }
    if(found==0){
        printf("Contacts not found!\n");
        return;
    }
    int edit,editOption;
    printf("Enter S.no to Edit: ");
    scanf("%d",&edit);
    if(edit<1||edit>=sn){
        printf("Invalid S.no!\n");
        return;
    }
    sn=1;
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if((option == 1 && strstr(addressBook->contacts[i].name, search) != NULL) ||
           (option == 2 && strcmp(addressBook->contacts[i].phone, search) == 0))
        {
            if(sn== edit)
            {
                printf("\n1. Edit Name\n");
                printf("2. Edit Phone\n");
                printf("3. Edit Email\n");
                printf("Enter your option: ");
                scanf("%d", &editOption);

                if(editOption == 1)
                {
                    printf("Enter new name: ");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                }
                else if(editOption == 2)
                {
                    printf("Enter new phone: ");
                    scanf(" %19s", addressBook->contacts[i].phone);
                }
                else if(editOption == 3)
                {
                    printf("Enter new email: ");
                    scanf(" %49s", addressBook->contacts[i].email);
                }
                else
                {
                    printf("Invalid option!\n");
                    return;
                }

                printf("Contact updated successfully!\n");
                return;
            }
            sn++;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	int option,found=0,sno=1;
    char search[50];
    printf("1. Delete by Name\n");
    printf("2. Delete by Phone Num\n");
    printf("Enter your option: ");
    scanf("%d",&option);
    if(option==1){
        printf("Enter name: ");
        scanf(" %[^\n]",search);
    }
    else if(option==2){
        printf("Enter phone number: ");
        scanf("%[^\n]",search);
    }
    else{
        printf("Invalid Option\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++){
        if((option == 1 && strstr(addressBook->contacts[i].name, search) != NULL) ||(option == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)){
            if(found==0){
                printf("\nContact Details:\n");
                printf("%-5s %-20s %-15s %-25s\n","S.No","Name","Phone","Email");
            }
            printf("%-5d %-20s %-15s %-25s\n",sno,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            sno++;
            found=1;
        }
    }
    if(found==0){
        printf("Contacts not found!\n");
        return;
    }
    int deleteNo;
    printf("Enter the S.No to delete: ");
    scanf("%d",&deleteNo);
    sno = 1;
    for(int i = 0; i < addressBook->contactCount; i++){
        if((option == 1 &&strstr(addressBook->contacts[i].name, search) != NULL) ||(option == 2 &&strcmp(addressBook->contacts[i].phone, search) == 0)){
            if(sno == deleteNo){
                char choice;
                printf("Do you want to delete this contact?(y/n): ");
                scanf(" %c",&choice);
                if(choice=='y'||choice=='Y'){
                    for(int j = i; j < addressBook->contactCount - 1; j++){
                        addressBook->contacts[j] =addressBook->contacts[j + 1];
                    }
                    addressBook->contactCount--;
                    printf("Contact deleted successfully!\n");
                }
                else if(choice=='n'|| choice=='N'){
                    printf("Contact deletion cancelled!\n");
                }
                else{
                    printf("Invalid choice!\n");
                }
                return;
            }
            sno++;
        }
    }
    printf("Invalid S.No!\n");
}


