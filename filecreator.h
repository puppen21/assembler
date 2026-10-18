#ifndef FILECREATOR_H
#define FILECREAOTR_H
#include "symboltable.h"


/**
* create_ob_file will create the .ob file in the requested format
* @param filename - name of the file
* @param ICF - final instructions counter
* @param DCF - final data counter
* @param symbol_head - a pointer to the symbol table head
* @param code_image - a pointer to the code image
* @param data_image - a pointer to the data image
* @return will return 1 on success, 0 on error
*/
int create_ob_file(char *filename,  int ICF, int DCF, Symbol_Node *symbol_head, unsigned char *code_image ,unsigned char *data_image);


/**
* create_ent_file will create .ent file in requested format
* @param filename - name of the file
* @param symbol_head - a pointer to the symbol table head
* @return will return 1 on success, 0 on error
*/
int create_ent_file(char *filename, Symbol_Node *symbol_head);


/**
* create_ext_file will create .ext file in requested format
* @param filename - name of the file
* @param extern_head - a pointer to the extern table head
* @return will return 1 on success, 0 on error
*/
int create_ext_file(char *filename, Extern_Node *extern_head);


/**
* creation_of_files will call all 3 creation functions
* @param filename - name of the file
* @param ICF - final instructions counter
* @param DCF - final data counter
* @param symbol_head - a pointer to the symbol table head
* @param code_image - a pointer to the code image
* @param data_image - a pointer to the data image
* @param extern_head - a pointer to the extern table head
* @return will return 1 on success, 0 on error
*/
int creation_of_files(char *filename, int ICF, int DCF, Symbol_Node *symbol_head, unsigned char *code_image, unsigned char *data_image, Extern_Node *extern_head);
#endif
