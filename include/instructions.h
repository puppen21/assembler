#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H
#include "symboltable.h"
#include "mcrohelpers.h"

/*Will be used in the Instruction node to identify which type the instruction is*/
typedef enum {
  R_TYPE,
  I_TYPE,
  J_TYPE
  }Inst_Type;


/*Used to maintain the properties of all instructions, will be used in a const table, according to the table from the project manual*/
typedef struct Instruction {
  char name[10]; /*Longest instruction is 4(5 including \0?) but taking extra lol*/
  Inst_Type type; /*Instruction type R\I\J*/
  int req_params;/*Number of params the instruction requires*/
  int funct; /*funct number*/
  int opcode;
  } Instruction;


/**
* is_word_instruction will check whether the input string is an instruction
* @param word - the input string
* @return will return a pointer to the instruction name in the table or NULL if its not an instruction name
*/
const Instruction *is_word_instruction(char word[]);


/**
* validate_r_params will check whether the parameters in a R instruction line are in the correct format(registers)
* @param param_num - number of parameters
* @param parameters - a pointer to an array containing the parameters 
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return will return 1 on success, 0 on error
*/
int validate_r_params(int param_num, char *parameters[],int line_num, char *filename);


/**
* validate_i_params will check whether the parameters in a I instruction line are in the correct format
* @param opcode - will be used to identify the format of the parameters
* @param parameters - a pointer to an array containing the parameters 
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return will return 1 on success, 0 on error
*/
int validate_i_params(int opcode, char *parameters[],int line_num, char *filename);


/**
* validate_J_params will check whether the parameters in a J instruction line are in the correct format
* @param opcode - will be used to identify the format of the parameters
* @param parameters - a pointer to an array containing the parameters 
* @param line_num - line number for error printing
* @param filename - filename for error printing
* @return will return 1 on success, 0 on error
*/
int validate_j_params(int opcode, char *parameters[],int line_num, char *filename);


/**
* instruction_syntax is the mother engine, which essentially is responsible for understanding what to do with a instructioin line and doing it
* @param operator - a pointer to the instruction used in the line
* @param param_num - number of parameters inputted by the user
* @param parameters - a pointer to an array containing the parameters 
* @param line_num - line number for error printing
* @param code_image - a pointer to the code image
* @param IC - a pointer to the instruction counter
* @param filename - filename for error printing
* @return will return 1 on success, 0 on error
*/
int instruction_syntax(const Instruction *operator,int param_num,char *parameters[],int line_num, unsigned char *code_image, int *IC, char *filename);

#endif
