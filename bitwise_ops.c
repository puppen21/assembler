#include <stdlib.h>
#include "bitwise_ops.h"
#include "utils.h"
#include "errors.h"
#include "globals.h"

unsigned long R_to_machine_code(const Instruction *operator,char *parameters[]) {
  int rs,rt,rd,opcode,funct;
  unsigned long temp_code = 0;
  opcode = operator -> opcode;
  funct = operator -> funct;
   
  /*Note we grab the parameter starting from the 2nd index since the 1st index is $*/
  /*Move instructions, 2 parameters*/
  if(opcode == 1) {/*Identifier for move instructions*/
    rs = atoi(&parameters[FIRST_PARAMETER][1]);
    rt = 0;
    rd = atoi(&parameters[SECOND_PARAMETER][1]);
  }
  
  /*3 Parameters*/
  else {
    rs = atoi(&parameters[FIRST_PARAMETER][1]);
    rt = atoi(&parameters[SECOND_PARAMETER][1]);
    rd = atoi(&parameters[THIRD_PARAMETER][1]);
  }
  
  /*Building the machine code according to the manual, matching each parameter in its destined field*/
  temp_code = temp_code | (opcode << SHIFT_OPCODE);/*Bits 26-31*/
  temp_code = temp_code | (rs << SHIFT_RS);/*21-25*/
  temp_code = temp_code | (rt << SHIFT_RT);/*16-20*/
  temp_code = temp_code | (rd << SHIFT_RD);/*11-15*/
  temp_code = temp_code | (funct << SHIFT_FUNC);/*6-10*/
  
  return temp_code;
}

unsigned long I_to_machine_code(const Instruction *operator,char *parameters[]) {
  int rs,rt,opcode,immed;
  unsigned long temp_code = 0;
  opcode = operator -> opcode;
  
  /*Formatting for these opcodes: REG,REG,LABEL*/
  if(opcode >= I_BRANCH_MIN_OPCODE && opcode <= I_BRANCH_MAX_OPCODE) {
    rs = atoi(&parameters[FIRST_PARAMETER][1]);
    rt = atoi(&parameters[SECOND_PARAMETER][1]);
    
    /*Building the machine code according to the manual, matching each parameter in its destined field*/
    temp_code = temp_code | (opcode << SHIFT_OPCODE);/*26-31*/
    temp_code = temp_code | (rs << SHIFT_RS);/*21-25*/
    temp_code = temp_code | (rt << SHIFT_RT);/*16-20*/
    return temp_code;
  }
  
  /*This format is REG,IMMED,REG*/
  immed = atoi(parameters[SECOND_PARAMETER]);
  /*Grabbing the num without the $*/  
  rs = atoi(&parameters[FIRST_PARAMETER][1]);
  rt = atoi(&parameters[THIRD_PARAMETER][1]);
  
  temp_code = temp_code | (opcode << SHIFT_OPCODE);/*26-31*/
  temp_code = temp_code | (rs << SHIFT_RS);/*21-25*/
  temp_code = temp_code | (rt << SHIFT_RT);/*16-20*/
  temp_code = temp_code | (immed & MASK_TWO_BYTES);/*incase immed is a negative, to comply with two's complement*/ 
  
  return temp_code;
}

unsigned long J_to_machine_code(const Instruction *operator, char *parameters[]) {
  int opcode,reg;
  unsigned long temp_code = 0;
  opcode = operator -> opcode;
  
  /*Universal for all J instructions bits 26-31*/
  temp_code = temp_code | (opcode<<SHIFT_OPCODE);
  
  /*JMP case*/
  if(opcode == JMP_OPCODE) {
    
    /*register case*/
    if(is_register(parameters[FIRST_PARAMETER])) {
      reg = atoi(&parameters[FIRST_PARAMETER][1]);
      temp_code = temp_code | reg;/*Saving to bits 0-24*/
      temp_code = temp_code | (1<<REG_LABEL_SHIFT);/*1 in the 25th bit*/
    }
    
    /*label case we dont have to do anything because by default the 25th bit is 0*/
    /*hlt la or call dont require any work in the first pass*/
  }
  return temp_code;
}

/*Will add the machine_code of a line into code image following little-endian*/
int add_to_code_image(unsigned long machine_code, unsigned char *code_image, int *IC) {
  code_image[*IC] = machine_code & MASK_ONE_BYTE;/*First address stores bits 0-7 the least significant and so on....*/
  code_image[*IC+OFFSET_SECOND_ADDRESS] = (machine_code>>SHIFT_ONE_BYTE) & MASK_ONE_BYTE;/*8-15*/
  code_image[*IC+OFFSET_THIRD_ADDRESS] = (machine_code>>SHIFT_TWO_BYTES) & MASK_ONE_BYTE;/*16-23*/
  code_image[*IC+OFFSET_FOURTH_ADDRESS] = (machine_code>>SHIFT_THREE_BYTES) & MASK_ONE_BYTE;/*23-31*/
  return 1;
}

/*Will be used in the second pass to encode the labels into the already written code image following little endian*/
int adjust_code_image(unsigned char *code_image, int IC, int byte_size, unsigned long value) {
  int i;
  
  for(i=0; i<byte_size; i++) {/*Saving into the i address the i least significant*/
    code_image[IC+i] = (value>>(BITS_PER_BYTE*i)) & MASK_ONE_BYTE;/*Incase of a negative value*/
  }
  return 1;
}

/*Created this function specifically for J type because they use 25!! bits instead of a number dividable by 8*/
int J_adjust_code_image(unsigned char *code_image, int IC, int byte_size, unsigned long value) {
  adjust_code_image(code_image, IC, byte_size, value);
  
  /*Accessing the 25th bit which sits at the 4th address, and comparing it to the 25th bit of the address*/
  code_image[IC+OFFSET_FOURTH_ADDRESS] = code_image[IC+OFFSET_FOURTH_ADDRESS] | (value>>SHIFT_THREE_BYTES & 1);/*Masked it with 1 for safety*/
  
  return 1;
}

int add_to_data_image(unsigned char *data_image, int *DC, int byte_size, long num) {


  /*Note how we used 0xFF in each iteration, incase num is a negative value*/
  /*Using little endian, least significant first, then shifting right to get the 2nd least significant and so on...*/
  if(byte_size == ONE_BYTE) {/*.db*/
    data_image[*DC] = num & MASK_ONE_BYTE;
  } else if(byte_size == TWO_BYTES) {/*.dh*/
    data_image[*DC] = num & MASK_ONE_BYTE;
    data_image[*DC+OFFSET_SECOND_ADDRESS] = (num>>SHIFT_ONE_BYTE) & MASK_ONE_BYTE;
  } else if(byte_size == FOUR_BYTES) {/*.dw*/
    data_image[*DC] = num & MASK_ONE_BYTE;
    data_image[*DC+OFFSET_SECOND_ADDRESS] = (num>>SHIFT_ONE_BYTE) & MASK_ONE_BYTE;
    data_image[*DC+OFFSET_THIRD_ADDRESS] = (num>>SHIFT_TWO_BYTES) & MASK_ONE_BYTE;
    data_image[*DC+OFFSET_FOURTH_ADDRESS] = (num>>SHIFT_THREE_BYTES) & MASK_ONE_BYTE;
  }
  
  *DC = *DC + byte_size;/*Updating DC*/
  return 1;
}

int is_in_range(long num, int byte_size ,int line_num, char *filename) {
  long max_bit_size,min_bit_size;/*Long so we don't overflow when shifting*/
  
  /*Calculating maximum and minimum sizes allowed according to the byte size*/
  max_bit_size = (1L << ((byte_size*BITS_PER_BYTE) - 1))-1; /*2^(byte_size-1) -1*/
  min_bit_size = -(1L << ((byte_size*BITS_PER_BYTE) - 1)); /*-(2^(byte_size-1))*/
      
  /*Must not exceed the maximum byte size value*/
  if(num > max_bit_size || num < min_bit_size) {
    error_exec_bounds(line_num, num, min_bit_size, max_bit_size, filename);
    return 0;
  }
    
  return 1;
}
  
