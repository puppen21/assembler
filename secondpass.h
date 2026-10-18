#ifndef SECONDPASS_H
#define SECONDPASS_H
#include "symboltable.h"


/**
* firstpass_exec is the progenitor of the second pass
* @param filename - name of the file
* @param symbol_head - a pointer to the symbol table head
* @param symbol_tail - a pointer to the symbol table tail
* @param extern_head - a double pointer to the extern table head
* @param extern_tail - a double pointer to the extern table tail
* @param code_image - a pointer to the code image
* @param data_image - a pointer to the data image
* @param ICF - a pointer to final instructions counter
* @param DCF - a pointer to final data counter
* @return will return 1 on success, 0 on error
*/
int secondpass_exec(char *filename, Symbol_Node *symbol_head, Symbol_Node *symbol_tail, Extern_Node **extern_head, Extern_Node **extern_tail, unsigned char *code_image, unsigned char *data_image, int *ICF, int *DCF);

#endif
