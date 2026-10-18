#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "instructions.h"
#include "globals.h"
#include "errors.h"
#include "utils.h"
#include "bitwise_ops.h"

/*The instruction table from the project manual defined as Instrution node*/
const Instruction instruction_table[] = {/*constant because its predefined and wont be changed*/
  /*Where ever the funct is non existent I wrote -1*/
  {"add", R_TYPE, 3, 1, 0}, {"sub", R_TYPE, 3, 2, 0}, {"and", R_TYPE, 3, 3, 0}, {"or", R_TYPE, 3, 4, 0}, {"nor", R_TYPE, 3, 5, 0}, {"move", R_TYPE, 2, 1, 1}, {"mvhi", R_TYPE, 2, 2, 1}, {"mvlo", R_TYPE, 2, 3, 1}, 
  
  {"addi", I_TYPE, 3, -1, 10}, {"subi", I_TYPE, 3, -1, 11}, {"andi", I_TYPE, 3, -1, 12}, {"ori", I_TYPE, 3, -1, 13}, {"nori", I_TYPE, 3, -1, 14}, {"bne", I_TYPE, 3, -1, 15}, {"beq", I_TYPE, 3, -1, 16}, {"blt", I_TYPE, 3, -1, 17}, {"bgt", I_TYPE, 3, -1, 18}, {"lb", I_TYPE, 3, -1, 19}, {"sb", I_TYPE, 3, -1, 20}, {"lw", I_TYPE, 3, -1, 21}, {"sw", I_TYPE, 3, -1, 22}, {"lh", I_TYPE, 3, -1, 23}, {"sh", I_TYPE, 3, -1, 24},
  
  {"jmp", J_TYPE, 1, -1, 30}, {"la", J_TYPE, 1, -1, 31}, {"call", J_TYPE, 1, -1, 32}, {"hlt", J_TYPE, 0, -1, 63}
  };


/*Since we will return a pointer to an element in a constant array*/
const Instruction *is_word_instruction(char word[]) {
  int i;
  
  for(i=0;i<INSTRUCTIONS_NUM;i++) {
    if((strcmp(word,instruction_table[i].name))==0) {/*Name is an instruction name */
      return &instruction_table[i];
    }
  }
  return NULL;/*Not found*/
}

int validate_r_params(int param_num, char *parameters[],int line_num, char *filename) {
  int i = 0;
  
  /*Iterating, can only be register*/
  for(i=0;i<param_num;i++) {
    if(!is_register(parameters[i])) {/*param is not a register*/
      error_exec_variable(INVALID_REGISTER, line_num, parameters[i], filename);
      return 0;
    }
  }
  return 1;
}

    
int validate_i_params(int opcode,char *parameters[], int line_num, char *filename) {
  /*Now we have to split to 2 parts, opcode 15 to 18 follows the format: register, register, label
  * while the other follow: register,immediate,register*/
    
  if(opcode >= I_BRANCH_MIN_OPCODE && opcode <= I_BRANCH_MAX_OPCODE) {/*Register register label*/
    if(!is_register(parameters[FIRST_PARAMETER])) {/*Invalid*/
      error_exec_variable(INVALID_REGISTER, line_num, parameters[FIRST_PARAMETER], filename);
      return 0;
    }
      
    if(!is_register(parameters[SECOND_PARAMETER])) {/*Invalid*/
      error_exec_variable(INVALID_REGISTER, line_num, parameters[SECOND_PARAMETER], filename);
      return 0;
    }
      
    if(!is_syntax_valid(parameters[THIRD_PARAMETER],0)) {/*Invalid*/
      error_exec_variable(INVALID_LABEL, line_num, parameters[THIRD_PARAMETER], filename);
      return 0;
    }
  }
    
  else {/*All other operator codes of the I_TYPE*/
    if(!is_register(parameters[FIRST_PARAMETER])) {/*Invalid*/
      error_exec_variable(INVALID_REGISTER, line_num,parameters[FIRST_PARAMETER], filename);
      return 0;
    }
      
    if(!is_valid_num(parameters[SECOND_PARAMETER])) {/*Invalid*/
      error_exec_variable(INVALID_IMMEDIATE, line_num,parameters[SECOND_PARAMETER], filename);
      return 0;
    }
      
    if(!is_register(parameters[THIRD_PARAMETER])) {/*Invalid*/
      error_exec_variable(INVALID_REGISTER, line_num,parameters[THIRD_PARAMETER], filename);
      return 0;
    }
  }
  return 1;/*All is valid at this point*/
}

int validate_j_params(int opcode, char *parameters[], int line_num, char *filename) {
  
  if(opcode == JMP_OPCODE) {/*JMP case*/ 
    if(!is_register(parameters[FIRST_PARAMETER]) && !is_syntax_valid(parameters[FIRST_PARAMETER],0)) {/*Only register or label*/
      error_exec_variable(INVALID_REGISTER, line_num,parameters[FIRST_PARAMETER], filename);
      return 0;
    }
  }
  
   else if(opcode == HLT_OPCODE) {/*hlt not expecting any parameters*/
    return 1;
  }
  
  else {/*la and call, only label*/
    if(!is_syntax_valid(parameters[FIRST_PARAMETER],0)) {/*Invalid*/
      error_exec_variable(INVALID_LABEL, line_num, parameters[FIRST_PARAMETER], filename);
      return 0;
    }
  }
  return 1;
}

int instruction_syntax(const Instruction *operator,int param_num,char *parameters[],int line_num, unsigned char *code_image, int *IC, char *filename) {
  unsigned int machine_code;
  
  if(param_num > operator -> req_params) {/*If too many parameters*/
    error_exec_line(TOO_MANY_PARAMETERS, line_num, filename);
    return 0;
  }
  
  if(param_num < operator -> req_params) {/*Too few parameters*/
    error_exec_line(TOO_FEW_PARAMETERS,line_num, filename);
    return 0;
  }
  
  switch(operator -> type) {/*Checking which instruction type(R,I,J)*/
  
  case R_TYPE:
    if(!validate_r_params(param_num, parameters,line_num, filename)) {/*Parameters dont match the formatting*/
      return 0;
    }
    
    machine_code = R_to_machine_code(operator, parameters);/*Parameters match formatting, converting to binary*/
    break;
  
  case I_TYPE:
    if(!validate_i_params(operator -> opcode, parameters, line_num, filename)) {/*Parameters dont match the formatting*/
      return 0;
    }
    
    machine_code = I_to_machine_code(operator,parameters);/*Parameters match formatting, converting to binary*/
    break;
  
  case J_TYPE:
    if(!validate_j_params(operator -> opcode, parameters, line_num, filename)) {/*Parameters dont match the formatting*/
      return 0;
    }
    
    machine_code = J_to_machine_code(operator,parameters);/*Parameters match formatting, converting to binary*/
    break;
  }
  
  /*If no error will add the converted line to the code image and increment IC by 4*/
  add_to_code_image(machine_code,code_image,IC);
  
  *IC = *IC + FOUR_BYTES;
  return 1;/*All checks are done and all is valid*/
}
