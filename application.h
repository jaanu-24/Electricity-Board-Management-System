/*                                                    application.h                                                                  */


// #ifndef -> to prevent multiple inclusion of header file
#ifndef application_h
#define application_h

// maximum length of user id and request id
#define ID_LENGTH 10

// maximum length of string used 
#define STR_MAX_LENGTH 256

// strings which will be used to seprate data pf each line in given file
extern const char *DELIMITER;

// starting application
extern void start_application(void);

// show welcome screen
extern void welcome(void);

// show menu for operators with various options
extern void render_menu(void);

// add new user who request for electricity
extern void add_user_page(void);

// operator can view specific user and requests done by that user
extern void view_user_page(void);

// operator can add new request which is requested by specific user
extern void add_request_page(void);

// if operator wants to edit request
extern void edit_request_page(void);

// if operator wants to view specific content
extern void view_request_page(void);

/*  CLOSE APPLICATION AFTER OPERATOR COMPLETES HIS WORK  
    input : status of application
	input : message to display on the scnree in case of error
*/
extern void close_application(int exit_status, const char *message);

/*  FUNCTION WHICH SET CURSOR AT X, Y ON DISPLAY 
    input : X coordinate of screen
	input : Y coordinate of screen
*/
extern void gotoxy(int x, int y);

/*  FUNCTION WHICH DISPLAY MESSAGE AND ADDICITONAL INFO ON SCREEN
    input : message to be displayed
	input : additional info
*/
extern void show_dialogue_box(const char *message, char *info);

#endif
