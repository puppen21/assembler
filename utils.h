#ifndef UTILS_H
#define UTILS_H
#include <string.h>
#include <stdio.h>
#include <ctype.h>

typedef enum {
  COMMENT_LINE,
  INST_LINE,
  DIR_LINE,
  ERROR_404/*Not found*/
}Line_Type;

/**
* valid_suffix is a function that will check whether the input suffix is in the correct format
* @param filename - the name of the file
* @param suffix - the suffix that will be checked
* @return will return 1 if successful 0 upon failure
*/
int valid_suffix(char *filename,char *suffix);

/**
* replace_suffix is a function that will replace the current suffix with the requested suffix in a new string(Need to create the string before)
* @param filename - the name of the original file
* @param suffix - the suffix that will be inserted
* @param new_file - the string after the manipulation(needs to be declared b4 hand)
* @return will return 1
*/
int replace_suffix(char *file,char *suffix,char *new_file);

/**
* space_remover is a function that will remove all whitespaces in a string
* @param object - the input string
* @return will return 1
*/
int space_remover(char *object);

/**
* max_line_length will check whether a line is within the maximum allowed length
* @param line - the input line
* @return will return 1 if true, 0 if false
*/
int max_line_length(char line[]);

/**
* get_line will read a line from a file
* @param line - the variable which will hold the line
* @param fptr - the pointer to the file
* @return will return 1 if successful, 0 if nothing to add
*/
int get_line(char line[],FILE* fptr);


/**
* write_line will write a line into a file
* @param line - the input line
* @param fptr - the pointer to the file
* @param filename - the name of the file(incase of error)
* @return will return 1 if successful, 0 if failed
*/
int write_line(char line[],FILE* fptr,char filename[]);


/**
* file_remover will delete a file from the system
* @param filename - the name of the file
* @return will return 1 on success, 0 on failure
*/
int file_remover(char filename[]);


/* commas will check whether the line has valid comma placement
* @param line - the variable which will hold the line
* @param label_flag - indicates the required number of parameters, if label declared we add extra 1
* @return will return 1 if successful, 0 if nothing to add
*/
int commas(char *line, int label_flag);


/* is_valid_asicz_str checks specifically for .asciz directive if the syntax is valid
* @param parameter - the parameter after the .asciz call
* @param fptr - the pointer to the file
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return will return 1 if successful, 0 if nothing to add
*/
char* is_valid_asicz_str(char *parameter,int line_num, char *filename);


/* param_count will check the number of parameters in a instruction line and store the parameters
* @param params - the array which will store the params
* @param maximum_params - maximum number of allowed parameters
* @return will return the number of parameters inputted by the user
*/
int param_count(char *params[],int maximum_params);


/* is_register will check if param is a register
* @param reg - the parameter to be checked
* @return will return 1 if valid register, 0 if not correct register format
*/
int is_register(char reg[]);


/* is_valid_num will check if param is a valid num(can start with a -\+ and followed by digits)
* @param num - the parameter to be checked
* @return will return 1 if valid number, 0 if not correct number format
*/
int is_valid_num(char num[]);


/* is_label will check if a variable is a label calling(: in the end)
* @param name - the variable to be checked
* @return will return 1 if valid label, 0 if not a label call
*/
int is_label(char name[]);


/* line_type will check which line type a line is(INSTRUCTION\DIRECTIVE\BLANK\COMMENT)
* @param current_word - the first word in the line which will indicate what type of line it is
* @return will return the Line_Type node with the matching type
*/
Line_Type line_type(char *current_word);


/* is_syntax_valid will check whether a name is a reserved word and if its syntax is valid for declaration(macro or label)
* @param parameter - the macro\label to be checked
* @param parameter - the macro\label to be checked
* @return will return 0 if invalid format, -1 if reserved word, 1 if all is valid
*/
int is_syntax_valid(char parameter[], int is_macro);
#endif
