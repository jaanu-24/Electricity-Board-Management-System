/*                                                      helpers.h                                                                    */

#ifndef helpers_h
#define helpers_h

/* FLUSH BUFFER AFTER USER ENTER SOME INPUT
   IF WE WON'T FLUSH BUFFER THEN 'enter' PRESSED BY USER WILL BE STORED IN BUFFER, 
   AND IT WILL BEUSED AS AN INPUT TO NEXT I/O FUNCTION, WHICH CAUSE ISSUE 
*/
extern void flush_buffer(void);

/* FUNCTION WHICH RETURNS SINGLE STRING DELIMITED BY 'delimiter' from 'source'.
   ALSO WE WANT TO MODIFY 'source' AFTER READING TOKEN SO WE HAVE USED 'context' WHICH IS POINTER TO 'source', 
   WHICH WILL MODIFY INPUT ' source'

   input : delimited string
   input : delimiter by which string is seprated
   input : context 
   output : single token separated by delimiter
*/
extern char *tokenize_string(char *source, char const *delimiter, char **context);

#endif