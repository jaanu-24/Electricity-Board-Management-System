/*                                                    request.h                                                                      */

#ifndef request_h
#define request_h

#include "user.h"
#include <stdio.h>

/* TYPE OF REQUEST STATUS - PENDING, IN PROCESS, REJECTED */

typedef enum request_status
{
	PENDING,
	IN_PROCESS,
	REJECTED

}request_status;

// FUNCTION WILL RETURN STRING BASED ON 'request_status' 
char *get_request_status_string(request_status);

/* STRUCTURE WHICH STORES DATA OF USER */

typedef struct Request
{
	unsigned long request_id;
	User * requested_by;
	request_status status;
	char *comment;
	char *address;

}Request;

/* REQUEST FILE NAME IN WHICH DATA OF ALL REQUESTS WILL BE STORED */
extern const char *request_file_name;

/* GLOBAL VARIABLE WHICH CONTAINS DATA OF ALL REQUESTS */
extern Request **requests;

/* GLOBAL VARIBALE WHICH STORES TOTAL COUNT OF ALL REQUESTS */
extern unsigned long number_of_requests;

/* GLOBAL FILE POINTERS */
extern FILE *request_fp;

/* VARIABLE TRACKS LAST INSERTED REQUEST ID */
extern unsigned long last_request_id;

/* FUNCTION WHICH GIVE 'request' based on their 'request_id' 
   input : request id
   output : pointer to 'user' which contains request info in struct 
*/
extern Request *get_request(unsigned long request_id);

/* FUNCTION WHICH CONVERTS 'request' DATA INTO STRING 
   input : request info in struct
   output : comma separated string of request_info 
*/
char *get_request_string(Request *request);

/* FUNCTION WHICH CONVERTS STRING INTO 'request' DATA
   input : comma separated string of request info
   output : pointer to 'request' which contains request info in struct
*/
Request *get_request_info(char *request_info_string);

/* FUNCTION WHICH READS ALL LINES FROM FILE, CONVERTS AND RETURN ARRAY OF ALL REQUESTS
   input : FILE pointer of user file
   output : pointer to array of all requests 
*/
Request **read_all_requests_from_file(FILE *fp);

/* FUNCTION WHICH REPLACE SPECIFIC REQUEST IN FILE
   input : FILE pointer of request file
   input : request to be replaced
*/
void replace_request_in_file(FILE *fp, Request *request);

/* FUNCTION QHICH RETURNS ALL REQUEST DETAILS, FOR GIVEN USER ID
   input : user id
   input : address of variable which contains number of request
   output : pointer to array of all requests of specified user
*/
Request **get_request_of_user(unsigned long user_id, int *request_count);

/* FUNCTION WHICH RELEASES MEMORY CREATED BY REQUESTS (heap) */
void release_requests(void);

#endif