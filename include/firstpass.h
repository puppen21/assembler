#ifndef FIRSTPASS_H
#define FIRSTPASS_H
#include "mcrohelpers.h"
#include "symboltable.h"


/**
* firstpass_exec is the progenitor of the first pass
* @param filename - name of the file
* @param macro_head - a pointer to the macro table head
* @param symbol_head - a double pointer to the symbol table head
* @param symbol_tail - a double pointer to the symbol table tail
* @param code_image - a pointer to the code image
* @param data_image - a pointer to the data image
* @param ICF - a pointer to final instructions counter
* @param DCF - a pointer to final data counter
* @return will return 1 on success, 0 on error
*/
int firstpass_exec(char *filename, Macro_Node *macro_head, Symbol_Node **symbol_head, Symbol_Node **symbol_tail, unsigned char *code_image, unsigned char *data_image, int *ICF, int *DCF);

#endif
