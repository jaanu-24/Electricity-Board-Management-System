/*                                                  application.c                                                                    */

#include "application.h"
#include "user.h"
#include "request.h"
#include "helpers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *DELIMITER;

void start_application()
{
	user_fp = fopen(user_file_name, "a+");
	request_fp = fopen(request_file_name, "a+");

	if (user_fp == NULL || request_fp == NULL)
	{
		printf("Something went WRONG, while opening database file.\n");
		printf("Please make sure that file %s resides in the current directory\n", user_file_name);
		getchar();
		return;
	}

	users = read_all_users_from_file(user_fp);
	requests = read_all_requests_from_file(request_fp);

	// show welcome page
	welcome();
}

void welcome()
{
	system("clear");

	gotoxy(25, 5);
	printf("WELCOME TO ELECTRICITY BOARD\n");
	gotoxy(27, 23);
	printf("Press any KEY to continue");
	getchar();
	render_menu();
}

void render_menu()
{
	unsigned char choice = 0;
	char user_count_label[STR_MAX_LENGTH];

	system("clear");

	gotoxy(25, 5);
	printf("Select any option from below");
	gotoxy(25, 7);
	printf("1. Add new user");
	gotoxy(25, 8);
	printf("2. View user");
	gotoxy(25, 9);
	printf("3. Add new connection request");
	gotoxy(25, 10);
	printf("4. Edit existing request");
	gotoxy(25, 11);
	printf("5. View request");
	gotoxy(25, 12);
	printf("6. Exit");

	sprintf(user_count_label, "Total Users : %lu and Total Requests : %lu", number_of_users, number_of_requests);
	gotoxy(0, 24);
	printf("%s", user_count_label);
	gotoxy(30, 15);
	printf("Enter your choice : ");
	gotoxy(50, 15);
	scanf("%c", &choice);
	flush_buffer();

	switch (choice)
	{
	case '1':
		add_user_page();
		break;
	case '2':
		view_user_page();
		break;
	case '3':
		add_request_page();
		break;
	case '4':
		edit_request_page();
		break;
	case '5':
		view_request_page();
		break;
	case '6':
		close_application(EXIT_SUCCESS, "");
	default:
		close_application(EXIT_SUCCESS, "");
		break;
	}
}

void add_user_page()
{
	unsigned long user_id = last_user_id + 1;
	char user_name[STR_MAX_LENGTH];
	char user_contact[ID_LENGTH + 2];
	char user_id_string[STR_MAX_LENGTH];

	User user;
	char *user_info_string = NULL;
	const char *enter_detail_label = "Enter details of user (All fields are required) ";
	char user_name_label[100] = "Enter user name : ";
	char user_contact_label[50] = "Enter user contact : ";

	system("clear");

	gotoxy(0, 1);
	printf("%s", enter_detail_label);

	gotoxy(0, 3);
	printf("%s", user_name_label);
	
	gotoxy(0, 4);
	printf("%s", user_contact_label);

	gotoxy((int)strlen(user_name_label), 3);
	scanf("%[^\n]s", user_name);
	flush_buffer();

	gotoxy((int)strlen(user_contact_label), 4);
	scanf("%s", user_contact);
	flush_buffer();

	user.user_id = user_id;
	user.user_name[100] = user_name;
	user.user_contact[50] = user_contact;

	user_info_string = get_user_string(&user);

	fseek(user_fp, 0, SEEK_END);
	fputs(user_info_string, user_fp);
	fputs("\n", user_fp);

	free(user_info_string);

	release_requests();
	release_users();

	users = read_all_users_from_file(user_fp);
	requests = read_all_requests_from_file(request_fp);

	sprintf(user_id_string, "User Id : %lu", user_id);
	show_dialogue_box("User added successfully", user_id_string);
	render_menu();

}

void view_user_page()
{
	unsigned long user_id = 0;
	User *user = NULL;
	Request **user_requests = NULL;
	int user_requests_count = 0;
	int line_offset = 1;

	system("clear");

	printf("Enter user id : ");
	scanf("%lu", &user_id);
	flush_buffer();

	user= get_user(user_id);
	if(user == NULL)
	{
		system("clear");
		show_dialogue_box("No such user exists.", "");
		render_menu();
		return;
	}
	system("clear");
	printf("User Details\n");

	printf("\nUser Id : %lu", user->user_id);
	printf("\nUser Name : %s", user->user_name);
	printf("\nUser Contact : %s", user->user_contact);

	user_requests = get_request_of_user(user_id, &user_requests_count);
	gotoxy(41, 1);

	if(user_requests == NULL)
	{
		printf("Request Details\n");
		gotoxy(41, 3);
		printf("No requests made by this user");
		gotoxy(0, 24);
		printf("Press any key to return to main menu");
		getchar();
		render_menu();
		return;
	}

	printf("Request Details");

	for(int i = 0; i < user_requests_count; i++)
	{
		line_offset += 2;
		gotoxy(41, line_offset++);
		printf("Request Id : %lu", user_requests[i]->request_id);
		gotoxy(41, line_offset++);
		printf("Request Status : %s", get_request_status_string(user_requests[i]->status));
		gotoxy(41, line_offset++);
		printf("Comments : %s", user_requests[i]->comment);
		gotoxy(41, line_offset++);
		printf("Address : %s", user_requests[i]->address);
	}

	free(user_requests);
	gotoxy(0, 24);
	printf("Press any key to return to main menu");

	getchar();
	render_menu();

}

void view_request_page()
{
	unsigned long request_id = 0;
	Request *request = NULL;
	system("clear");
	printf("Enter request is : ");
	scanf("%lu", &request_id);
	flush_buffer();

	request = get_request(request_id);
	if(request == NULL)
	{
		system("clear");
		show_dialogue_box("No such request exists", "Please contact administration.");
		render_menu();
		return;
	}
	system("clear");
	printf("Request Details\n");

	printf("\nRequest Id : %lu", request->request_id);
	printf("\nRequested By : %s (id : %lu)", request->requested_by->user_name, request->requested_by->user_id);
	printf("\nAddress : %s", request->address);
	printf("\nComments : %s", request->comment);

	gotoxy(0, 24);
	printf("Press any key to return to main menu");
	getchar();
	render_menu();
}

void add_request_page()
{
	unsigned long request_id = last_request_id + 1;
	unsigned long user_id = 0;

	char comment[STR_MAX_LENGTH];
	char address[STR_MAX_LENGTH];

	char request_id_string[STR_MAX_LENGTH];

	User *user = NULL;
	Request request;

	char *request_info_string = NULL;
	const char *enter_detail_label = "Enter details of Requesr made by user ";
	const char *user_id_label = "Enter user id : ";
	const char *request_comment_label = "Enter any comment (optional) : ";
	const char *request_address_label = "Enter address : ";
	system("clear");

	gotoxy(0, 1);
	printf("%s", enter_detail_label);
	gotoxy(0, 3);
	printf("%s", user_id_label);
	gotoxy(0, 4);
	printf("%s", request_comment_label);
	gotoxy(0, 5);
	printf("%s", request_address_label);

	gotoxy((int)strlen(user_id_label), 3);
	scanf("%lu", &user_id);
	flush_buffer();

	gotoxy((int)strlen(request_comment_label), 4);
	fgets(comment, STR_MAX_LENGTH, stdin);

	if(strcmp(comment, "\n") == 0)
	{
		strcpy(comment, "");
	}
	else
	{
		comment[strlen(comment) - 1] = '\0';
	}

	gotoxy((int)strlen(request_address_label), 5);
	scanf("%[^\n]s", address);
	flush_buffer();

	user = get_user(user_id);

	if(user == NULL)
	{
		system("clear");
		show_dialogue_box("No such user exists.", "Please contact adminitration.");
		render_menu();
	}
	request.request_id = request_id;
	request.requested_by = user;
	request.status = PENDING;
	request.comment = comment;
	request.address = address;

	request_info_string = get_request_string(&request);

	fseek(request_fp, 0, SEEK_END);
	fputs(request_info_string, request_fp);
	fputs("\n", request_fp);

	free(request_info_string);
	release_requests();

	release_users();
	users = read_all_users_from_file(user_fp);
	requests = read_all_requests_from_file(request_fp);
	sprintf(request_id_string, "Request Id : %lu", request_id);
	show_dialogue_box("Request added successfully.", request_id_string);
	render_menu();
}

void edit_request_page()
{
	unsigned long request_id = 0;
	request_status new_status = PENDING;
	char new_comment[STR_MAX_LENGTH];
	Request *request = NULL;
	char *enter_new_status_label = "Enter request status : ";
	char *enter_new_status_suggestion_label = "(1 -> In progress, 2 -> Rejected)";
	char *enter_new_comment_label = "Enter any comments : ";

	system("clear");
	printf("Enter Request id : ");
	scanf("%lu", &request_id);
	flush_buffer();

	request = get_request(request_id);

	if(request == NULL)
	{
		system("clear");
		show_dialogue_box("No such request exists.", "");
		render_menu();
		return;
	}

	printf("\nRequest Details\n");
	printf("\nRequest Id : %lu", request->request_id);
	printf("\nRequested By : %s (id : %lu)", request->requested_by->user_name, request->requested_by->user_id);
	printf("\nRequested Status : %s", get_request_status_string(request->status));
	printf("\nAddress : %s", request->address);
	printf("\nComments : %s", request->comment);

	printf("\n\n*******************************************************************************************************************");
	
	printf("\nEnter new Details\n\n");
	printf("%s", enter_new_status_label);
	printf("\n%s", enter_new_status_suggestion_label);

	gotoxy((int)strlen(enter_new_status_label), 14);
	scanf("%d", &new_status);
	flush_buffer();

	printf("\n%s", enter_new_comment_label);
	fgets(new_comment, STR_MAX_LENGTH, stdin);

	if(strcmp(new_comment, "\n") == 0)
	{
		strcpy(new_comment, request->comment);
	}
	else
	{
		new_comment[strlen(new_comment) - 1] = '\0';
	}
	request->status = new_status;

	free(request->comment);
	request->comment = strdup(new_comment);
	replace_request_in_file(request_fp, request);
	release_requests();
	release_users();

	users = read_all_users_from_file(user_fp);
	requests = read_all_requests_from_file(request_fp);
	show_dialogue_box("Request updated successfully.", "");
	render_menu();
}

void close_application(int status, const char *message)
{
	fclose(user_fp);
	fclose(request_fp);
	release_users();
	release_requests();
	system("clear");
	printf("%s", message);
	exit(status);
}

void show_dialogue_box(const char *message, char *id)
{
	int message_length = (int)strlen(message);
	const char *press_any_key = "Press any key to continue";
	int info_length = (int)strlen(press_any_key);
	int left_offset = 15;
	int length = 50;
	int line_offset = 9;

	system("clear");

// LINE 1
	gotoxy(left_offset, line_offset++);
	printf("*****************************************************");

// LINE 2
	gotoxy(left_offset, line_offset);
	printf("*");

// LINE 3
	gotoxy(left_offset + length - 1, line_offset++);
	printf("*");

	gotoxy(left_offset, line_offset);
	printf("*");

	gotoxy(left_offset, line_offset);
	printf("*");
	gotoxy((80 - message_length) / 2, line_offset);
	printf("%s", message);
	gotoxy(left_offset + length - 1, line_offset++);
	printf("*");

	if(strcmp(id, "") != 0)
	{
		// LINE 4
		gotoxy(left_offset, line_offset);
		printf("*");
		gotoxy((int)((80 - strlen(id)) / 2), line_offset);
		printf("%s", id);
		gotoxy(left_offset + length - 1, line_offset++);
		printf("*");

	}

	// LINE 5
	gotoxy(left_offset, line_offset);
	printf("*");
	gotoxy((int)((80 - info_length) / 2), line_offset);
	printf("%s", press_any_key);
	gotoxy(left_offset + length - 1, line_offset++);
	printf("*");

	// LINE 6
	gotoxy(left_offset, line_offset);
	printf("*");
	gotoxy(left_offset + length - 1, line_offset++);
	printf("*");

	// LINE 7
	gotoxy(left_offset, line_offset);
	printf("*****************************************************");

	getchar();
}

void gotoxy(int x, int y)
{
	printf("%c[%d;%df", 0x1B, y, x);
}