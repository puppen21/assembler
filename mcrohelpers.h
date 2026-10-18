#ifndef MCROHELPERS_H
#define MCROHELPERS_H
#include "globals.h"

/*Line nodes that store the lines attached to macros, will be used as a secondary linked list*/
typedef struct Line_Node {
  char line[MAX_LINE_LEN];
  struct Line_Node *next;
  } Line_Node;
  
  
/*Macro node which stores lines, and will be used for a linked list*/
typedef struct Macro_Node {
  char macro_name[MAX_LINE_LEN];/*Macro name wouldnt exceed the length of a line*/
  struct Macro_Node *next;
  struct Line_Node *head_line;
  struct Line_Node *tail_line;
  } Macro_Node;


/**
* macro_adder is a function responsible for adding a newly declared macro to the linked list
* @param macro_head - a double pointer to the head of the linked list(double because we will manipulate it)
* @param macro_tail - a double pointer to the end of the linked list(double because we will manipulate it)
* @param macro - the name of the newly declared macro
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return a Macro_Node pointer to the new macro node, or NULL on failure
*/
Macro_Node* macro_adder(Macro_Node **macro_head,Macro_Node **macro_tail,char macro[],int line_num, char *filename);


/**
* was_macro_declared is a function that will check whether an existing macro name already exists
* @param macro_head - a pointer to the head of the linked list
* @param macro - the name of the newly declared macro
* @return Will return a Macro_Node pointer to the macro node, or NULL if macro doesnt exist
*/
Macro_Node* was_macro_declared(Macro_Node *macro_head,char macro[]);


/**
* is_macro_valid will check if the macro name is valid
* @param macro_head - a pointer to the head of the linked list
* @param macro - the name of the newly declared macro
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return 1 if valid, 0 if not
*/
int is_macro_valid(Macro_Node *macro_head,char macro[], int line_num, char *filename);


/**
* macro_define is a function that will assemble all of the before mentioned functions to validate and add a new macro to the linked list
* @param macro_head - a double pointer to the head of the linked list(double because we will manipulate it)
* @param macro_tail - a double pointer to the end of the linked list(double because we will manipulate it)
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return a Macro_Node pointer to the macro node, or NULL on failure
*/
Macro_Node* macro_define(Macro_Node **macro_head,Macro_Node **macro_tail,int line_num, char *filename);


/**
* add_line_to_macro is a function that will add the lines from the file into the macro
* @param input_line - the line that needs to be added
* @param macro - a pointer to the macro which holds the line
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return a Line_Node pointer to the line node, or NULL on failure
*/
Line_Node* add_line_to_macro(char input_line[],Macro_Node* macro,int line_num, char *filename);


/**
* macro_writer is a function that will grab the lines out of the active macro and paste them into the new am file
* @param current_macro - a pointer to the active macro
* @param to_ptr - a pointer to the am file
* @param file_name - the am file name
* @return Will return 1 upon success or 0 upon failure
*/
int macro_writer(Macro_Node *current_macro,FILE* to_ptr,char file_name[]);


/**
* free_macro_table is a function that will free the memory allocated to the linked list in memory of the macro table
* @param macro_head - a pointer to the head of the linked list
* @return Will return 1
*/
int free_macro_table(Macro_Node *macro_head);
#endif
