#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
void listContacts(AddressBook *addressBook) 
{
            printf("\n===============================================================\n");
            printf("Sorting Menu");
            printf("\n===============================================================\n");
            printf("1. Sort By Name\n");
            printf("2. Sort By Phone Number\n");
            printf("3. Sort By Email\n");
            printf("Enter Your Sort Choice: ");
            int sortChoice;
            scanf(" %d",&sortChoice); 
    switch(sortChoice)
    {
        case 1 :
        printf("Sorting By Name\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name) > 0)
                {
                    Contact temp = addressBook -> contacts[j];
                    addressBook->contacts[j] = addressBook ->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
       printf("\n+--------+-------------------------+------------------+------------------------------+\n");
       printf("| %-6s | %-23s | %-16s | %-28s |\n","Sr.No", "Name", "Contact", "Email id");
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       for (int i = 0; i < addressBook->contactCount; i++)
       {
       printf("| %-6d | %-23s | %-16s | %-28s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
       }
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       break;

        case 2 :
        printf("Sorting By Phone\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone) > 0)
                {
                    Contact temp = addressBook -> contacts[j];
                    addressBook->contacts[j] = addressBook ->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
       printf("\n+--------+-------------------------+------------------+------------------------------+\n");
       printf("| %-6s | %-23s | %-16s | %-28s |\n","Sr.No", "Name", "Contact", "Email id");
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       for (int i = 0; i < addressBook->contactCount; i++)
       {
       printf("| %-6d | %-23s | %-16s | %-28s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
       }
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       break;

        case 3:
        printf("Sorting By Email\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email) > 0)
                {
                    Contact temp = addressBook -> contacts[j];
                    addressBook->contacts[j] = addressBook ->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
       printf("\n+--------+-------------------------+------------------+------------------------------+\n");
       printf("| %-6s | %-23s | %-16s | %-28s |\n","Sr.No", "Name", "Contact", "Email id");
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       for (int i = 0; i < addressBook->contactCount; i++)
       {
       printf("| %-6d | %-23s | %-16s | %-28s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
       }
       printf("+--------+-------------------------+------------------+------------------------------+\n");
       break;

       default :
       printf("\n-----Invalid Sort Chioce Please Try Again-----\n");
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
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
    printf("Address book is full!\n");
    return;
    }
    int res,duplicate;
    printf("Enter name to create : ");
    char create_name[50];
    while(1)
    {
    scanf(" %[^\n]",create_name);
    res = validate_name(create_name);
    if(res)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,create_name);
        break;
    }
    else
    {
        printf("Invalid name to create contact\n");
        printf("Enter valid name : ");
    }
    }

    printf("Enter mobile number to create : ");
    char create_phone[50];
    while (1)
    {
    scanf(" %[^\n]",create_phone);
    res = validate_phone(create_phone);
    if(res)
    {
        duplicate = 0;
        for(int i=0;i<addressBook->contactCount;i++)
        {
        if(strcmp(addressBook->contacts[i].phone,create_phone) == 0)
        {
            duplicate = 1;
            break;
        }
        }
        if(duplicate)
        {
        printf("Entered mobile number exist in contact list!\n");
        printf("Enter Unique Mobile Number : \n");
        }
        else
        {
         strcpy(addressBook->contacts[addressBook->contactCount].phone,create_phone);
         break;
        }
    }
    else
    {
        printf("Invalid mobile number to create contact\n");
        printf("Enter valid mobile number : ");
    }
    }

    printf("Enter email to create : ");
    char create_email[50];
    while(1)
    {
    scanf(" %[^\n]",create_email);
    res = validate_email(create_email);
    if(res)
    {
        duplicate = 0;
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].email,create_email) == 0)
            {
                duplicate = 1;
                break;
            }
        }
        if(duplicate)
        {
        printf("Entered email exist in contact list!\n");
        printf("Enter unique email : ");
        }
        else
        {
        strcpy(addressBook->contacts[addressBook->contactCount].email,create_email);
        break;
        }
    }
    else
    {
        printf("Invalid email to create contact\n");
        printf("Enter valid email : ");
    }
    }
    addressBook->contactCount++;
    printf("\n===============================================================\n");
    printf("New Contact Created Successfully!");
    printf("\n===============================================================\n");  
}

void searchContact(AddressBook *addressBook) 
{
    printf("\n===============================================================\n");
    printf("Search Menu");
    printf("\n===============================================================\n");
    printf("1. Search By Name\n");
    printf("2. Search By Mobile Number\n");
    printf("3. Search By Email\n");
    int searchChoice , i;
    int found = 0,res;
    printf("Enter Your Search Choice : ");
    scanf(" %d",&searchChoice);
    switch (searchChoice)
    {
        int ret;
        case 1 :
        ret = search_name(addressBook);
        if(ret == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        }
        break;

        case 2 :
        ret = search_phone(addressBook);
        if(ret == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        }
        break;

        case 3: 
        ret = search_email(addressBook);
        if(ret == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        }
        break;

        default : 
        printf("\n-----Invalid Search Choice Please Try Again-----\n");
    }
}    

void editContact(AddressBook *addressBook)
{
    printf("\n===============================================================\n");
    printf("Edit Menu");
    printf("\n===============================================================\n");
    printf("1. Edit Name\n");
    printf("2. Edit Mobile Number\n");
    printf("3. Edit Email Id\n");
    printf("Enter your edit choice : ");
    int editchoice;
    scanf(" %d",&editchoice);
    int res;
    switch (editchoice)
    {
    case 1 :
    res = search_name(addressBook);
    if(res == 0)
    {
       printf("----------------------------------\n");
       printf("Contact Not Found!\n");
       printf("----------------------------------\n");
    }
    else
    {
       char name[50];
       int ind;
       printf("Enter New Name : ");
       scanf(" %[^\n]", name);
       if(validate_name(name))
       {
       printf("Enter Index : ");
       scanf(" %d", &ind);
       if(ind >= 1 && ind <= addressBook->contactCount)
       {
        strcpy(addressBook->contacts[ind - 1].name, name);
        printf("\n===============================================================\n");
        printf("Contact Updated Successfully!");
        printf("\n===============================================================\n");
       }
       else
       {
        printf("\nEntered index invalid to edit contact!\n");
        printf("Please Try Again\n");
       }
       }
       else
       {
       printf("\nEntered name invalid to edit contact!\n");
       printf("Please Try Again\n");
       }
    }
    break;

    case 2 : 
    res = search_phone(addressBook);
    if(res == 0)
    {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
    }
    else
    {
    char phone[20];
    printf("Enter New Phone Number : ");
    scanf(" %[^\n]", phone);
    if(validate_phone(phone))
    {
        int ind;
        int duplicate = 0;
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                    duplicate = 1;
                    break;
            }
        }
        if(duplicate == 1)
        {
                printf("\nEntered phone number already exist in contact list!\n");
                printf("Please Try Again\n");
                return;
        }
        printf("Enter index : ");
        scanf(" %d", &ind);
        if(ind >= 1 && ind <= addressBook->contactCount)
        {
            strcpy(addressBook->contacts[ind - 1].phone, phone);
            printf("\n===============================================================\n");
            printf("Contact Updated Successfully!");
            printf("\n===============================================================\n");
        }
        else
        {
            printf("\nInvalid index to edit contact!\n");
            printf("Please Try Again\n");
            return;
        }
    }
    else
    {
        printf("\nInvalid Phone Number!\n");
        printf("Please Try Again\n");
    }
    }
    break;

    case 3 : 
    res = search_email(addressBook);
    if(res == 0)
    {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
    }     
    else
    {
    char email[20];
    printf("Enter New Email Id : ");
    scanf(" %[^\n]", email);
    if(validate_email(email))
    {
        int ind;
        int duplicate = 0;
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }
            if(duplicate == 1)
            {
                printf("\nEmail already exist in contact list!\n");
                printf("Please Try Again\n");
                return;
            }
            printf("Enter index : ");
            scanf(" %d", &ind);
            if(ind >= 1 && ind <= addressBook->contactCount)
            {
                strcpy(addressBook->contacts[ind - 1].email, email);
                printf("\n===============================================================\n");
                printf("Contact Updated Successfully!");
                printf("\n===============================================================\n");
            }
            else
            {
                 printf("\nInvalid index to edit contact!\n");
                 printf("Please Try Again\n");
            }
    }
    else
    {
        printf("Invalid Email Id!\n");
        printf("Please Try Again\n");
    }
    }
        default :
        printf("\n-----Invalid Edit Choice-----\n");
    }
}
void deleteContact(AddressBook *addressBook)
{
    printf("\n===============================================================\n");
    printf("Delete Menu");
     printf("\n===============================================================\n");
    printf("1. Delete By Name\n");
    printf("2. Delete By Mobile Number\n");
    printf("3. Delete By Email\n");
    int deleteChoice , i;
    int found,res,ind_val;
    printf("Enter Your Delete Choice : ");
    scanf(" %d",&deleteChoice);
    switch (deleteChoice)
    {
        case 1 :
        char delete_name[50];
        printf("Enter name to delete : ");
        scanf(" %[^\n]",delete_name);
        res = validate_name(delete_name);
        ind_val= 0;
        found = 0;
        if(res)
        {
        for(i=0;i<addressBook->contactCount;i++)
        {
            if(strcasecmp(addressBook->contacts[i].name,delete_name) == 0)
            {
            printf("\n+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
            printf("+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("+------+-----------------+--------------+-----------------------------+\n");
            ind_val = i+1;
            found++;
            }
        }
        if(found)
        {
            if(found > 1)
            {
                printf("Which contact you want to delete : ");
                scanf(" %d",&ind_val);
            }
            for(int j=ind_val-1;j<addressBook->contactCount;j++)
            {
                    addressBook->contacts[j] = addressBook->contacts[j+1];
            }
            addressBook->contactCount--;
            printf("\n===============================================================\n");
            printf("Contact Deleted Successfully!");
            printf("\n===============================================================\n");
        }
        }    
         if(res == 0 || found == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        }
        break;

        case 2 :
        char delete_phone[20];
        printf("Enter mobile number to delete : ");
        scanf(" %[^\n]",delete_phone);
        res = validate_phone(delete_phone);
        found = 0;
        ind_val = 0;
        if(res)
        {
            for(i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,delete_phone) == 0)
                {
                printf("\n+------+-----------------+--------------+-----------------------------+\n");
                printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
                printf("+------+-----------------+--------------+-----------------------------+\n");
                printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                printf("+------+-----------------+--------------+-----------------------------+\n");
                ind_val = i+1;
                found = 1;
                }
            }
            if(found == 1)
            {
                for(int j=ind_val-1;j<addressBook->contactCount;j++)
                {
                      addressBook->contacts[j] = addressBook->contacts[j+1];
                }
                addressBook->contactCount--;
                printf("\n===============================================================\n");
                printf("Contact Deleted Successfully!");
                printf("\n===============================================================\n");
            }
        }
        if(res == 0 || found == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        }
        break;

        case 3: 
        char delete_email[20];
        printf("Enter the email to delete : ");
        scanf(" %[^\n]",delete_email);
        res = validate_email(delete_email);
        found = 0;
        ind_val = 0;
        if(res)
        {
            for(i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].email,delete_email) == 0)
                {
                    printf("\n+------+-----------------+--------------+-----------------------------+\n");
                    printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
                    printf("+------+-----------------+--------------+-----------------------------+\n");
                    printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    printf("+------+-----------------+--------------+-----------------------------+\n");
                    ind_val = i+1;
                    found = 1;
                }
            }
            if(found == 1)
            {
                printf("Sr.No\tName\t\tMobile No.\t\tEmail\n");
                for(int j=ind_val-1;j<addressBook->contactCount;j++)
                {
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                }
                addressBook->contactCount--;
                printf("\n===============================================================\n");
                printf("Contact Deleted Successfully!");
                printf("\n===============================================================\n");
            }
        }
        if(res == 0 || found == 0)
        {
        printf("----------------------------------\n");
        printf("Contact Not Found!\n");
        printf("----------------------------------\n");
        break;
        }
        default : 
        printf("\n-----Invalid Delete Choice-----\n");
    }
}
int validate_name(char *name_input)
{
    int i =0;
    if(name_input[0] == ' ')
    return 0;
    while(name_input[i] != '\0')
    {
        if(!(((name_input[i] >= 'a' && name_input[i] <= 'z') || (name_input[i] >= 'A' && name_input[i] <= 'Z')) || name_input[i] == ' '))
        {
              return 0;
        }
        i++;
    }
    return 1;
}
int validate_phone(char *phone_input)
{
    int i=0, count = 0;
    if(!(phone_input[0] >= '6' && phone_input[0] <= '9'))
    return 0;
    while(phone_input[i] != '\0')
    {
        
        if(!(phone_input[i] >= '0' && phone_input[i] <= '9'))
        {
            return 0;
        }
        count++;
        i++;
    }
    if(count == 10)
    {
         return 1;
    }
    else
    return 0;
}
int validate_email(char *email_input)
{
    int len = 0, count = 0;
    while(email_input[len] != '\0')
    {
        if(email_input[len] != '@')
        {
        count++;
        }
        len++;
    }

    if(email_input[len-1] != 'm' || email_input[len-2] != 'o' || email_input[len-3] != 'c' || email_input[len-4] != '.' || len < 4)
    {
            return 0;
    }

    if(count >= 6 )
    {
        int i = 0;
        int at_count = 0;
        int at_position = 0;
        while(email_input[i] != '\0')
        {
            if(!((email_input[i] >= 'a' && email_input[i] <= 'z') || (email_input[i] >= '0' && email_input[i] <= '9') || email_input[i] == '.' || email_input[i] == '@'))
            {
            return 0;
            }
            if(email_input[i] == '@')
            {
                at_count++;
                at_position = i;
            }
            i++;
        }
        if(at_count != 1 || at_position == 0 || at_position == len - 1)
        {
            return 0;
        }

        if(!(((email_input[at_position-1] >= 'a' && email_input[at_position-1] <= 'z') || (email_input[at_position-1] >= '0' && email_input[at_position-1] <= '9')) &&
        (email_input[at_position+1] >= 'a' && email_input[at_position+1] <= 'z')))
        {
        return 0;
        } 
    }
    else
    {
        return 0;
    }
    return 1;
}
int search_name(AddressBook *addressBook)
{
        char search_name[20];
        printf("Enter name to search : ");
        scanf(" %[^\n]",search_name);
        int found = 0;
        int res = validate_name(search_name);
        if(res)
        {
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcasecmp(addressBook->contacts[i].name,search_name) == 0)
            {
            printf("\n+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
            printf("+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("+------+-----------------+--------------+-----------------------------+\n");
            found = 1;
            }
        }
        }
        if(res ==  0 || found == 0)
        return 0;
        else
        return 1;
    }
int search_phone(AddressBook *addressBook)
{
        char search_phone[20];
        printf("Enter mobile to search : ");
        scanf(" %[^\n]",search_phone);
        int res = validate_phone(search_phone);
        int found = 0;
        if(res)
        {
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,search_phone)==0)
            {
            printf("\n+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
            printf("+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("+------+-----------------+--------------+-----------------------------+\n");
            found = 1;
            }
        }
        }
        if(res ==  0 || found == 0)
        return 0;
        else
        return 1;
}
int search_email(AddressBook *addressBook)
{
        char search_email[50];
        printf("Enter email to search : ");
        scanf(" %[^\n]",search_email);
        int res = validate_email(search_email);
        int found = 0;
        if(res)
        {
        for(int i=0;i<addressBook->contactCount;i++)
        {           
            if(strcmp(addressBook->contacts[i].email,search_email)==0)
            {
            printf("\n+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4s| %-15s | %-12s | %-27s |\n","Sr.No", "Name", "Contact", "Email Id");
            printf("+------+-----------------+--------------+-----------------------------+\n");
            printf("| %-4d | %-15s | %-12s | %-27s |\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("+------+-----------------+--------------+-----------------------------+\n");
            found = 1;
            }
        }
        }
        if(res ==  0 || found == 0)
        return 0;
        else
        return 1;
}

