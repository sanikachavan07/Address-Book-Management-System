#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.csv","w");
    fprintf(fp,"%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.csv","r");
    if(fp == NULL)
    {
        perror("");
        return;
    }
    fscanf(fp,"%d",&addressBook->contactCount);
    if(addressBook->contactCount == 0)
    {
        printf("Contact count is zero\n");
    }
    for(int i=0; i<addressBook->contactCount;i++)
    {
        fscanf(fp," %[^,], %[^,],%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}
