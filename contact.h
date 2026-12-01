#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount; 
} AddressBook;


void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);


int validate_name(char *s);
int validate_phone(char *s);
int validate_mail(char *s);
int search_by_phone(AddressBook *addressBook);
int search_by_mail(AddressBook *addressBook);
int search_by_name(AddressBook *addressBook);

void clear_stdin();
int alphabet(char ch);
int strstr_case_insensitive(char s1[],char s2[]);
int strcmp_case_insensitive(char s1[],char s2[]);
int numeric(char ch);
int number_exists(AddressBook *addressBook,char *s);


#endif
