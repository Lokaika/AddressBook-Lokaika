#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *savecontact = fopen("contact.csv","w");
    if(savecontact==NULL){
        printf("File not opening!\n");
        return;
    }
    fprintf(savecontact,"Total Contacts: %d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++){
        fprintf(savecontact,"%s ,%s ,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(savecontact);
    printf("Contacts saved successfully.\n");
  
}

void loadContactsFromFile(AddressBook *addressBook) {
    
}