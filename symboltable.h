#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H
#include "utils.h"
#include "globals.h"
#include "mcrohelpers.h"

/*Differentiating the available symbol types*/
typedef enum {
  CODE_TYPE,
  DATA_TYPE,
  EXTERN_TYPE
} Symbol_Type;


/*Save the properties of a label and create a linked list*/
typedef struct Symbol_Node {
  char symbol_name[MAX_SYMBOL_SIZE];/*As written in the project book*/
  int memory_address;
  Symbol_Type type;
  int is_entry;
  struct Symbol_Node *next;
} Symbol_Node;


/*Will be used in the 2nd pass to print out the .ext file*/
typedef struct Extern_Node {
  char symbol_name[MAX_SYMBOL_SIZE];
  int memory_address;
  struct Extern_Node *next;
} Extern_Node;


/**
* was_symbol_declared is a function that will check whether a symbol was already declared
* @param symbol_head - a pointer to the head of the linked list
* @param symbol - the name of the newly declared symbol
* @return Will return a pointer to the existing symbol node, or NULL if symbol doesnt exist
*/
Symbol_Node* was_symbol_declared(Symbol_Node *symbol_head,char symbol[]);


/**
* is_label_valid will check if a label syntax is valid and that it has not been declared before
* @param symbol_head - a pointer to the head of the linked list
* @param symbol - the name of the newly declared label
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return 1 if valid, 0 if not
*/
int is_label_valid(Symbol_Node *symbol_head,Macro_Node *macro_head,char symbol[], int line_num, char *filename);


/**
* add_symbol is a function responsible for adding a newly declared symbol to the linked list
* @param symbol_head - a double pointer to the head of the linked list(double because we will manipulate it)
* @param symbol_tail - a double pointer to the end of the linked list(double because we will manipulate it)
* @param name - the name of the newly declared symbol
* @param address_symbol - the address where the symbol was called
* @param type - a Symbol_Type type indicating whats the type of the symbol(Extern,data,code)
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return a pointer to the new symbol node, or NULL on failure
*/
Symbol_Node* add_symbol(Symbol_Node **symbol_head,Symbol_Node **symbol_tail,char *name,int address,Symbol_Type type,int line_num, char *filename);

/**
* add_extern_node is a function responsible for adding a extern call to the linked list
* @param extern_head - a double pointer to the head of the linked list(double because we will manipulate it)
* @param extern_tail - a double pointer to the end of the linked list(double because we will manipulate it)
* @param address - the address where the extern was called
* @param name - the name of the extern symbol that was called
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return Will return a pointer to the new symbol node, or NULL on failure
*/
Extern_Node* add_extern_node(Extern_Node **extern_head, Extern_Node **extern_tail, int address, char *name, int line_num, char *filename);


/**
* free_symbol_table is a function that will free the memory allocated to the linked list in memory of the symbol table
* @param symbol_head - a pointer to the head of the linked list
* @return Will return 1
*/
int free_symbol_table(Symbol_Node *symbol_head);


/**
* free_extern_table is a function that will free the memory allocated to the linked list in memory of the extern table
* @param extern_head - a pointer to the head of the linked list
* @return Will return 1
*/
int free_extern_table(Extern_Node *extern_head);


/**
* update_symbol_table is a function that will update the final addresses of the data types to follow the addresses of the last code type
* @param symbol_head - a pointer to the head of the linked list
* @param ICF - final instructions counter, to add to the address
* @return Will return 1
*/
int update_symbol_table(Symbol_Node *symbol_head,int ICF);
#endif
