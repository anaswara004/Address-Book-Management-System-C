#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook) 
{
    printf("\n");
    printf("================================================================================\n");
    printf("                               CONTACT LIST                                  \n");
    printf("================================================================================\n");
    
    //Bubble sorting in alphabet order

    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-1-i;j++)
        {
            if(strcmp_case_insensitive(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                Contact temp;

                temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }
    }


    //Display contacts
    printf("%-6s%-23s %-15s %-50s\n","S.No","Name","Phone number","E-mail ID");
    printf("--------------------------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
     {
        printf("%-6d%-23s %-15s %-50s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
     }

    printf("--------------------------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook); //Load contacts from file during initialisation;
}

void saveAndExit(AddressBook *addressBook) 
{ 
   saveContactsToFile(addressBook); //Save contacts to file
   exit(EXIT_SUCCESS); //Exit program
}

void clear_stdin(void)
{
    //Remove unwanted characters from stdin
    int c=getchar();
    while(c!='\n')
    {
        c=getchar();
    }
    
}

int alphabet(char ch)
{
    //Check if character is an alphabet
    
    if((ch>='A' && ch<='Z') || (ch>='a' && ch<='z'))
    return 1; //valid alphabet


    return 0; //not an alphabet
}

int numeric(char ch) 
{
    //Check if character is a number
    if(ch>='0' && ch<='9')
    return 1; //valid number

    return 0; //not a number
}

int validate_name(char *s) 
{
    if(s[0]==0) //Empty name is invalid.
    {
        printf("Name cannot be empty.\n");
        return 0; //invalid
    }

    int alpha=0;

    int i=0;

    while(s[i]!=0) //Check if name contains only alphabets,spaces and dot.
    {
        if(!(alphabet(s[i])))
        {
            if(!(s[i]==' ' || s[i]=='.'))
            {
                printf("Name can contain only alphabets, spaces and '.' .\n");
                return 0; //invalid
            }
            
        }
        else
        {
            alpha=1;
        }
    
        i++;
    }

    if(alpha==0)
    {
        printf("Name must contain atleast one alphabet.\n");
        return 0;//name must contain atleast one alphabet
    }
    

    return 1; //valid
}

int number_exists(AddressBook *addressBook,char *s) 
{
    //Check if number exists in the addressbook.

    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,s)==0)
        {
            printf("Number already exists. Enter again. \n");
            return 1; //number exists
        }
            
    }
    return 0; //number does not exist previously
}

int email_exists(AddressBook *addressBook,char *s)
{
    //Check if e-mail exists in the addressbook
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,s)==0)
        {
            printf("E-mail already exists. Enter again. \n");
            return 1; //email exists
        }
        
    }
    return 0; //email does not exist previously.
}

int validate_phone(char *s)
{
    //validate phone number

    int i=0;
    if(s[0]==0)
    {
        printf("Phone number cannot be empty.\n");
        return 0; //invalid
    }

    while(s[i]!=0) 
    {
        if(!(s[i]>='0' && s[i]<='9'))
        {
            printf("Phone number must contain only digits.\n");
            return 0; //invalid
        }

        i++;   
    }

    if(strlen(s)==10) 
    return 1;  //valid

    else
    {
        printf("Phone number must contain exactly 10 digits.\n");
        return 0; //invalid
    }
    
}

int validate_mail(char *s)
{
    if(s[0]==0) 
    {
        printf("E-mail cannot be empty.\n");
        return 0; //invalid
    }

    int count_at=0;
    int count_dot=0;
    int at_index=-1;
    int dot_index=-1;

    int i=0;
    while(s[i])
    {
        if(s[i]=='@')
        {
            count_at++;
            at_index=i;  
        }

        if(s[i]=='.')
        {
            count_dot++;
            dot_index=i;
        }

        //E-mail must contain only lowercase alphabets,digits, '.' & '@'.
        if(!(s[i]>='a' && s[i]<='z'))
        {
            if(!numeric(s[i]))
            {
                if(!(s[i]=='@' || s[i]=='.'))
                {
                    printf("E-mail must contain only lowercase alphabets, digits, '.', and '@'.\n");
                    return 0; //invalid
                }
               
            }
            
        }
    i++;
    }

    //e-mail must contain exactly one '.' & one '@'
    if(count_at!=1 || count_dot!=1)
    {
        printf("E-mail must contain exactly one '.' & one '@'.\n");
        return 0; //invalid
    }


    //there must be some character(s) b/w '.' & '@'
    if(at_index+1>=dot_index)
    {
        printf("There must be some characters between '@' and '.'.\n");
        return 0; //invalid
    }
    

    //e-mail must end with '.com'
    if(strcmp(s+dot_index,".com")!=0)
    {
        printf("E-mail address must end with '.com'.\n");
        return 0; //invalid
    }
    
    
    return 1; //valid
}

int search_by_name(AddressBook *addressBook)
{
    
    int count=0,i,index;
    char name[30];
    printf("Enter name to search : ");

    scanf(" %29[^\n]",name);
    clear_stdin(); //clear input buffer
   
    int arr[addressBook->contactCount];

    //Logic to search contact by name
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strstr_case_insensitive(addressBook->contacts[i].name,name)==1)
        {
            arr[count]=i;
            count++;
        }
        
    }

    if(count==0)
    return -1; //contact not found

    else if(count==1)
    return arr[0]; //1 contact found with the name


    else
    {
        //Display all contacts which has the searched name
        printf("\nMultiple contacts found.");
        printf("\n---------------------------------------------------\n");
        printf("                  CONTACT DETAILS                  \n");
        printf("---------------------------------------------------\n");
    
        int s_no=1;
        for(int i=0;i<count;i++)
        {
            index=arr[i];
            {   printf("%d.\n",s_no++);
                printf("Name : %s\nPhone number : %s\nE-mail ID : %s\n",addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
                printf("\n");
            }       
        }
        printf("---------------------------------------------------\n");

        printf("Enter serial number of the contact to search : ");

        int choice;
        while(scanf( "%d",&choice)!=1 || choice>count || choice<1)
        {
            printf("Invalid serial number. Enter valid serial number : ");
            clear_stdin();
        }
        

        choice=choice-1;
        return arr[choice]; //return contact with the entered serial number
    
    }
}

int search_by_phone(AddressBook *addressBook)
{
    
    char phone[20];
    printf("Enter the phone number to search : ");

    scanf(" %19s",phone);
    clear_stdin(); //clear input buffer

    //Logic to search contact by phone number
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        return i; //return index of phone number
    }
    return -1;//phone number not found
}

int search_by_mail(AddressBook *addressBook)
{
    
    char mail[50];
    printf("Enter the E-mail id to search : ");
    scanf(" %49s",mail);
    clear_stdin(); //clear input buffer
    
    //logic to search contact by e-mail ID
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail)==0)
        return i; //return index of e-mail ID
    }
    return -1; //e-mail ID not found
}

int strstr_case_insensitive(char s1[],char s2[])
{
    //Logic to check for substring in main string(case insensitive)
    int i,j;
    for(i=0;s1[i]!=0;i++)
    {
        for(j=0;s2[j]!=0 && s1[i+j]!=0;j++)
        {
            char a=s1[i+j];
            char b=s2[j];

            //Convert uppercase to lowercase
            if(a>='A' && a<='Z')
            {
                a=a+32;
            }

            if(b>='A' && b<='Z')
            {
                b=b+32;
            }


            if(a!=b)
            {
                break;
            }
        }


        if(s2[j]==0)
        {
            return 1; //substring found in main string
        }
    }

    return 0; //substring not found in main string
}

int strcmp_case_insensitive(char s1[],char s2[])
{
    //Compare two strings(case insensitive)

    int i;
    for(i=0;s1[i]!=0 && s2[i]!=0;i++)
    {
            char a=s1[i];
            char b=s2[i];

            //Convert to lowercase
            if(a>='A' && a<='Z')
            a=a+32;

            if(b>='A' && b<='Z')
            b=b+32;

            if(a!=b)
            return a-b; //return difference
    }
    return s1[i]-s2[i]; //return difference

}

void createContact(AddressBook *addressBook)
{
    //Logic to create contact
    char str1[30], str2[20], str3[50];
    int res;


    do
    {
        printf("Enter name : ");
        scanf(" %29[^\n]", str1);
        clear_stdin();

        res=validate_name(str1); 
    }while(res==0); 

    do
    {
        printf("Enter phone number : ");
        scanf(" %19s",str2);
        clear_stdin();

        res=validate_phone(str2); 

        if(res==1 && number_exists(addressBook,str2)) //number must be unique
        {
            res=0;
        }
    }while(res==0);

    do
    {
        printf("Enter E-mail ID : ");
        scanf(" %49s",str3);
        clear_stdin();

        
        res=validate_mail(str3); 

        if(res==1 && email_exists(addressBook,str3)) //mail ID must be unique
        {
            res=0;
        }
    }while(res==0);


    //Save the contact
    int ind = addressBook->contactCount;
    strcpy(addressBook->contacts[ind].name, str1);
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactCount++;

    printf("\nContact created successfully.\n");

}

void searchContact(AddressBook *addressBook) 
{
     //Logic to search contact
    int choice;
    int res;

    do{

    printf("\n-----------Search Contact-----------\n");
    printf("1. Search by name\n");
    printf("2. Search by phone number\n");
    printf("3. Search by E-mail id\n");
    printf("4. Exit\n");
    printf("------------------------------------\n");

    printf("Enter choice : ");

    //validate user choice
    while(scanf(" %d",&choice)!=1)
    {
        printf("Invalid choice. Enter again : ");
        clear_stdin(); //clear input buffer
    }
    

    switch(choice)
    {
        case 1: 
        res=search_by_name(addressBook);

        if(res==-1)
        {
            printf("Contact not found.\n");
            continue;
        }

        else
        {
            printf("\n-------------------------------------------------------\n");
            printf("                   CONTACT DETAILS                     \n");
            printf("-------------------------------------------------------\n");
            printf("Name : %s\nPhone number : %s\nE-mail ID : %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
        }
        break;

        
        case 2:
    
        res=search_by_phone(addressBook);
        if(res==-1)
        {
            printf("Contact not found.\n");
            continue;
        }

        else
        {
            printf("\n---------------------------------------------------\n");
            printf("                  CONTACT DETAILS                  \n");
            printf("---------------------------------------------------\n");
            printf("Name : %s\nPhone number : %s\nE-mail ID : %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
        }
        break;

        
        case 3:
        res=search_by_mail(addressBook);

        if(res==-1)
        {
            printf("Contact not found.\n");
            continue;
        }
        else
        {
            printf("\n---------------------------------------------------\n");
            printf("                  CONTACT DETAILS                  \n");
            printf("---------------------------------------------------\n");
            printf("Name : %s\nPhone number : %s\nE-mail ID : %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
        }
        break;

        case 4:
        return;

        default:
        printf("\nInvalid choice.\n\n");

    }}while(choice!=4);

}

void editContact(AddressBook *addressBook)
{

    int choice;
    int ind;

    //Logic to search contact that is to be edited
    do{
        printf("\nSearch contact to edit by: \n");
        printf("1. Name\n");
        printf("2. Phone number\n");
        printf("3. E-mail id\n");
        printf("4. Exit\n");

        printf("Enter your choice : ");

        //validate user's choice
        while(scanf(" %d",&choice)!=1)
       {
         printf("Invalid choice. Enter again : ");
         clear_stdin(); //clear input buffer
       }
       

        ind=-1;
        switch(choice)
        {
            case 1:
            ind=search_by_name(addressBook);
            break;

            case 2:
            ind=search_by_phone(addressBook);
            break;

            case 3:
            ind=search_by_mail(addressBook);
            break;

            case 4:
            return;

            default:
            printf("\nInvalid choice. Enter choice again.\n\n");
            continue;
        }

        if(ind==-1)
        {
            printf("\nContact not found.\n");
            continue;
        }

        //Display contact that is to be edited 

        printf("\n---------------------------------------------------\n");
        printf("                  CONTACT DETAILS                  \n");
        printf("---------------------------------------------------\n");
        printf("Name : %s\nPhone number : %s\nE-mail ID : %s\n",addressBook->contacts[ind].name,addressBook->contacts[ind].phone,addressBook->contacts[ind].email);



        
        int editchoice;
        do{
            printf("\nWhat do you want to edit ? \n");
            printf("1. Name\n2. Phone number\n3. E-mail ID\n4. Exit\n");
            int ret;


            while(scanf(" %d",&editchoice)!=1)
            {
               printf("Invalid choice. Enter again : ");
               clear_stdin();
            }
            
            
            switch(editchoice)
            {
                //Edit name
                case 1:
                {
                char name[30];
                
                
                do{
                    printf("Enter new name : ");
                    scanf(" %29[^\n]",name);
                    clear_stdin();
                    ret=validate_name(name);
                }while(ret==0);

                strcpy(addressBook->contacts[ind].name,name);
                printf("\nName updated successfully.\n");
                break;
                }

                //Edit phone number
                case 2:
                {
                char phone[20];
                
                
                do{
                    printf("Enter new phone number : ");
                    scanf(" %19s",phone);
                    clear_stdin();
                    ret=validate_phone(phone);

                    if(ret==1)
                    {
                        if(strcmp(addressBook->contacts[ind].phone,phone)==0)
                    {
                        printf("\nEnter a different phone number.\n");
                        ret=0;
                    }

                    else if(number_exists(addressBook,phone))
                    {
                        ret=0;
                    }
                    }
                    
                }while(ret==0);

        
                strcpy(addressBook->contacts[ind].phone,phone);
                printf("\nPhone number updated successfully.\n");
                break;
                }


                //edit e-mail ID
                case 3:
                {
                char mail[50];
                
                do{
                    printf("Enter new E-mail ID : ");
                    scanf(" %49s",mail);
                    clear_stdin();
                    ret=validate_mail(mail);

                    if(ret==1)
                {
                    if(strcmp(addressBook->contacts[ind].email,mail)==0)
                    {
                        printf("\nEnter a different E-mail ID.\n");
                        ret=0;
                    }

                    else if(email_exists(addressBook,mail))
                    {
                        ret=0;
                    }
                }
                }while(ret==0);

                strcpy(addressBook->contacts[ind].email,mail);
                printf("\nE-mail updated succesfully.\n");
                break;
                }

                //Exit 
                case 4:
                break;

                default:
                printf("\nInvalid choice.\n\n");

            }
        }while(editchoice!=4);

      }while(choice!=4);

}

void deleteContact(AddressBook *addressBook)
{

    int choice;
	int ind;

    //Logic to search the contact to be deleted
    do{
        printf("\nSearch contact to delete by : \n1. Name\n2. Phone number\n3. E-mail id\n4. Exit\n");
        printf("\nEnter the choice : ");


        while(scanf(" %d",&choice)!=1)
       {
         printf("Invalid choice. Enter again : ");
         clear_stdin();
       }
       
       

        ind=-1;
        switch(choice)
        {
            case 1:
            ind=search_by_name(addressBook);
            break;

            case 2:
            ind=search_by_phone(addressBook);
            break;

            case 3:
            ind=search_by_mail(addressBook);
            break;

            case 4:
            return;

            default:
            printf("\nInvalid choice. Enter choice again.\n\n");
            continue;
        }

        if(ind==-1)
        {
            printf("Contact not found\n");
            continue;
        }


        //Logic to ask user for deletion confirmation
        char delete_confirm;

        printf("\nDo you want to delete the contact : \n");
        printf("\n---------------------------------------------------\n");
        printf("                  CONTACT DETAILS                  \n");
        printf("---------------------------------------------------\n");
        printf("Name : %s\nPhone number : %s\nE-mail ID : %s\nEnter Yes(Y)/No(N) : ",addressBook->contacts[ind].name,addressBook->contacts[ind].phone,addressBook->contacts[ind].email);
        

        
        while(1)
        {
            scanf(" %c",&delete_confirm);
            clear_stdin();
             

           //Logic to delete contact
           if(delete_confirm=='Y'||delete_confirm=='y')
           {
              for(int i=ind;i<addressBook->contactCount-1;i++)
              {
                addressBook->contacts[i]=addressBook->contacts[i+1];
              }

              addressBook->contactCount--;

              printf("\nContact deleted successfully.\n");
              return;

           } 

            else if(delete_confirm=='N'||delete_confirm=='n')
            return;

            else
            printf("\nInvalid choice. Enter Y or N : \n\n");
        }

    }while(choice!=4);
}