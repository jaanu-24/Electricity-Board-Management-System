/*                                                  user.h                                                                          */

#ifndef user_h
#define user_h

#include <stdio.h>

/* STRUCTURE TO STORE DATA OF USER */

typedef struct User
{
	unsigned long user_id;
	char user_name[100];
	char user_contact[50];

}User;

// User file name
extern const char *user_file_name;

// Global variable that has user's data
extern User **users;

// Global variable which stores total count of users
extern unsigned long number_of_users;

// Global file pointer
extern FILE *user_fp;

// Variable to track last inserted user id
extern unsigned long last_user_id;

/* FUNCTION WHICH GIVE 'user' BASED ON THEIR 'user_id' 
   input : user id
   output : pointer to 'user' which contains user's information in structure
*/
extern User *get_user(unsigned long user_id);


/* FUNCTION WHIXH CONVERTS 'user' DATA INTO STRING 
   input : user info in struct
   output : comma separated string of 'user_info'
*/
char *get_user_string(User *user);

/* FUNCTION WHICH CONVERTS STRING INTO 'user' DATA 
   input : comma separeted string of 'user_info'
   output : POinter to 'user' which contains all user info in struct
*/
User *get_user_info(char *user_info);

/* FUNCTION WHICH READS ALL LINES FROM FILE, CONERTS AND RETURNS ARRAY OF ALL USERS
   input : FILE pointer of user file
   output : pointer to array of all users
*/
User **read_all_users_from_file(FILE *fp);

/* FUNCTION WHICH REPLACE SPECIFIC USER IN FILE
   input : FILE pointer of user file
   input : user to be replaced
*/
void replace_user_in_file(FILE *fp, User *user);

/* FUNCTION WHICH RELEASES MEMORY CREATED BY USERS (heap) */
void release_users(void);

#endif