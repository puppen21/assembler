#ifndef BITWISE_OPS_H
#define BITWISE_OPS_H

#include "instructions.h"


/**
* R_to_machine_code will convert a R type instruction line into machine code
* @param operator - instruction used
* @param parameters - parameters passed to the instructions
* @return will return the line converted to binary(at least 4 bytes due to unsigned long)
*/
unsigned long R_to_machine_code(const Instruction *operator,char *parameters[]);


/**
* I_to_machine_code will convert a I type instruction line into machine code
* @param operator - instruction used
* @param parameters - parameters passed to the instructions
* @return will return the line converted to binary(at least 4 bytes due to unsigned long)
*/
unsigned long I_to_machine_code(const Instruction *operator,char *parameters[]);


/**
* J_to_machine_code will convert a J type instruction line into machine code
* @param operator - instruction used
* @param parameters - parameters passed to the instructions
* @return will return the line converted to binary(at least 4 bytes due to unsigned long)
*/
unsigned long J_to_machine_code(const Instruction *operator,char *parameters[]);


/**
* add_to_code_image will add a machine code into our code_image
* @param machine_code - the code we want to add
* @param code_image - a pointer to the code_image
* @param IC - a pointer to our instructions counter
* @return will return 1
*/
int add_to_code_image(unsigned long machine_code, unsigned char *code_image, int *IC);


/**
* adjust_code_image will modify the code image in the second pass to parse the unknown fields
* @param code_image - a pointer to the code_image
* @param IC - instructions counter
* @param byte_amount - amount of bytes we would like to change in the current address(up to 4)
* @param value - the value to be added to the code_image
* @return will return 1
*/
int adjust_code_image(unsigned char *code_image, int IC, int byte_size, unsigned long value);


/**
* a modification of adjust_code_image, because the number of bits is 25, which means we need to access the first bit in the 4th byte
* @param code_image - a pointer to the code_image
* @param IC - instructions counter
* @param byte_size - amount of bytes we would like to change in the current address(up to 4)
* @param value - the value to be added to the code_image
* @return will return 1
*/
int J_adjust_code_image(unsigned char *code_image, int IC, int byte_size, unsigned long value);


/**
* add_to_data_image will be used to add .db\.dh\.dw directive lines into data_image, and increment DC accordingly 
* @param data_image - a pointer to the code_image
* @param DC - pointer to our data counter
* @param byte_size - amount of bytes according to the respective directive
* @param num - the value to be added to the data_image
* @return will return 1
*/
int add_to_data_image(unsigned char *data_image, int *DC, int byte_size, long num);


/**
* will check if a given num is in the allowed byte size range
* @param num - the value to be checked
* @param byte_size - amount of bytes according to the respective directive
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return will return 0 if value is not in the allowed range, 1 on success
*/
int is_in_range(long num, int byte_size ,int line_num, char *filename);

#endif
