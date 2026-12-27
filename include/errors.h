#ifndef ERRORS_H
#define ERRORS_H

#include <stdio.h>

#define OPEN "Failed opening file"
#define CREATE "Failed creating file"
#define DELETE "Failed deleting file"
#define WRITE "Failed writing into the file"
#define FORMAT "Not in the correct format"
#define MEMORY "Failed to allocate memory"
#define LENGTH "Exceeded maximum allowed length"
#define SIZE "Exceeded maximum allowed size"
#define EXTRA_TEXT "Extraneous text after declaration"
#define MISSING_PARAMETER "Missing parameter after declaration"
#define MISSING_PARAMETERS "Missing parameters after declaration"
#define INVALID_DECLARATION "Invalid declaration"
#define ALREADY_DECLARED "Invalid declaration, already declared"
#define INVALID_COMMAND "Command does not exist"
#define NOTHING_AFTER_LABEL "Empty label declaration"
#define TOO_MANY_PARAMETERS "Too many parameters passed"
#define TOO_FEW_PARAMETERS "Too few parameters passed"
#define COMMAS "Invalid comma placement"
#define INVALID_LABEL "Invalid label declaration"
#define INVALID_IMMEDIATE "Invalid immediate declaration"
#define INVALID_MACRO "Invalid macro declaration"
#define INVALID_REGISTER "Invalid register declaration"
#define INVALID_TYPE "Invalid type declaration"
#define INVALID_INSTRUCTION "Invalid instruction name"
#define INVALID_DIRECTIVE "Invalid directive name"
#define INVALID_SYNTAX "Invalid syntax"
#define MISSING_QUOTES "Expected quotes"
#define RESERVED_WORD "Tried to define a reserved word"
#define SYMBOL_DOESNT_EXIST "Symbol doesn't exist"
#define LABEL_IS_EXTERN "Label declared must not be external"


/**
* Will print a general system error(e.g. no files were passed in assembler command line)
* @param error_type - the type of error from the define section
* @return will return 0
*/
int error_exec_general(const char error_type[]);


/**
* Will print a system specific file related error message, such as creating, deleting....
* @param error_type - the type of error from the define section
* @param filename - the name of the file
* @return will return 0
*/
int error_exec_system(const char error_type[],char filename[]);


/**
* Will print an error and state at which line the error happened
* @param error_type - the type of error from the define section
* @param line_num - line where error occurred 
* @param filename - the name of the file
* @return will return 0
*/
int error_exec_line(const char error_type[], int line_num, char *filename);


/**
* Will print a variable type error, such as already declared, and at which line
* @param error_type - the type of error from the define section
* @param line_num - line where error occurred 
* @param name - the variable name
* @param filename - the name of the file
* @return will return 0
*/
int error_exec_variable(const char error_type[], int line_num,char name[], char *filename);


/**
* Will print a number related error
* @param error_type - the type of error from the define section
* @param line_num - line where error occurred 
* @param val - the one causing the error
* @param filename - the name of the file
* @return will return 0
*/
int error_exec_num(const char error_type[], int line_num, long val, char *filename);


/**
* Will print a number related error
* @param line_num - line where error occurred 
* @param val - the one causing the error
* @param min_size - minimum allowed size
* @param max_size - maximum allowed size
* @param filename - the name of the file
* @return will return 0
*/
int error_exec_bounds(int line_num, long val, long min_size, long max_size, char *filename);
#endif
