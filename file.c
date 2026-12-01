#include <stdio.h>
#include<stdlib.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {


  FILE *fptr=fopen("contacts.csv","w"); //Opening file
  if(fptr==NULL)
  {
    printf("File not opened");
    exit(1);
  }

  fprintf(fptr,"#%d\n",addressBook->contactCount); //Number of contacts

  //Logic to save contacts to file
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fprintf(fptr,"%s, %s, %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fptr); //Closing file

}

void loadContactsFromFile(AddressBook *addressBook) {
  FILE *fp=fopen("contacts.csv","r"); //Opening file
  if(fp==NULL)
  {
    printf("File not opened");
    exit(1);
  }

  fscanf(fp,"#%d\n",&addressBook->contactCount); //Number of contacts


  //Loading files from file
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fscanf(fp," %[^,], %[^,], %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fp);//Closing file
}
