#ifndef DIRECTIVES_H
#define DIRECTIVES_H
#include "symboltable.h"
#include "mcrohelpers.h"


/**
* is_word_directive will check if a word is a directive, either with a dot or without a dot
* @param word - the word to be checked
* @return will return a pointer to the directive name, or NULL if not found
*/
const char *is_word_directive(char word[]);


/**
* calc_byte_size will check the directive name and return byte size accordingly(.db\.dh\.dw)
* @param directive - the directive to be checked
* @return will return the byte size
*/
int calc_byte_size(char directive[]);


/**
* add_asciz_to_image will add a asciz line directive to the data image and increment DC
* @param data_image - a pointer to the data image
* @param DC - a pointer to the data counter
* @param p_start - a pointer to the start of the string in asciz, 1 after the starting quote
* @return will return 1
*/
int add_asciz_to_image(unsigned char *data_image, int *DC, char *p_start);


/**
* directive_syntax is the mother engine, which essentially is responsible for understanding what to do with a directive line and doing it
* @param symbol_head - a double pointer to the head of the symbol table
* @param symbol_tail - a double pointer to the head of the symbol table
* @param macro_head - a pointer to the head of the symbol table
* @param directive - the directive input
* @param line_num - line number for error printing
* @param data_image - a pointer to the data image
* @param DC - a pointer to the data counter
* @param filename - filename for error printing
* @return will return 1 on success, 0 on error
*/
int directive_syntax(Symbol_Node **symbol_head, Symbol_Node **symbol_tail, Macro_Node *macro_head, char directive[], int line_num, unsigned char *data_image, int *DC, char *filename);

#endif
