#include <stdio.h>
#include <stdlib.h>
#include "globals.h"
#include "instructions.h"
#include "errors.h"
#include "utils.h"
#include "bitwise_ops.h"

int secondpass_exec(char *filename, Symbol_Node *symbol_head, Symbol_Node *symbol_tail, Extern_Node **extern_head, Extern_Node **extern_tail, unsigned char *code_image, unsigned char *data_image, int *ICF, int *DCF) {
  char line[MAX_LINE_LEN];
  char line_placeholder[MAX_LINE_LEN];
  FILE* from_ptr;
  int error_flag = 0;
  char *word_pointer;
  int line_num = 0;
  Line_Type linetype;
  int i;
  Symbol_Node *active_symbol;
  const Instruction *active_instruction;
  int current_address = IC_INITIAL_ADDRESS;/*The beginning of the memory address*/

  /*Opening the input file and if unable will pop an error*/
  if((from_ptr = fopen(filename,"r"))==NULL) {
    error_exec_system(OPEN,filename);
    return 0;
  }
  
  /*Reading the lines from the file*/
  while(get_line(line,from_ptr)!=0) {
    line_num++;
    
    strcpy(line_placeholder, line);/*Copying to placeholder*/
    word_pointer = strtok(line_placeholder, " \r\t\n");/*First word*/
    
    /*Blank line skip*/
    if(word_pointer == NULL) {
      continue;
    }
    
    /*Ignore the label grab the 2nd word*/
    if(is_label(word_pointer)) {
      word_pointer = strtok(NULL, " \r\t\n");
    }
    
    /*Figuring out the line type*/
    linetype = line_type(word_pointer);
    
    switch(linetype) {
      
      /*Skip comment line*/
      case COMMENT_LINE:
        continue;
        
      /*Not a blank,error,directive,instruction*/  
      case ERROR_404:
        error_exec_line(INVALID_COMMAND, line_num, filename);
        error_flag = 1;
        continue;
      
      /*Directive*/
      case DIR_LINE:
      
        /*Skip all directive lines except for entry*/
        if((strcmp(word_pointer,".entry")!=0)) {
          continue;
        }
        
        /*Entry*/
        else {
          /*Grabbing the label name and checking whether its in the symbol table*/
          word_pointer = strtok(NULL," \r\t\n");
          
          active_symbol = was_symbol_declared(symbol_head, word_pointer);
          
          /*Symbol was not found in the table*/
          if(active_symbol == NULL) {
            error_flag = 1;
            error_exec_variable(SYMBOL_DOESNT_EXIST, line_num, word_pointer, filename);/*Cant use entry with a non existent symbol*/
            continue;
          }
          
          /*Else it exists, so we change turn entry flag*/
          active_symbol -> is_entry = 1;
          continue;
          
        }
      /*Instruction*/
      case INST_LINE:
        
        /*Grabbing the instruction properties*/
        active_instruction = is_word_instruction(word_pointer);
        
        /*If I type and is beq,bne,blt,bgt*/
        if(active_instruction -> opcode >= I_BRANCH_MIN_OPCODE && active_instruction -> opcode <= I_BRANCH_MAX_OPCODE) {
        
          /*Now the 3rd parameter is the label and its valid from the first pass*/
          for(i=0; i<=THIRD_PARAMETER; i++) {
            word_pointer = strtok(NULL, " \r\n\t,");
          }
          
          active_symbol = was_symbol_declared(symbol_head, word_pointer);
          
          /*Not declared*/
          if(active_symbol == NULL) {
            error_flag = 1;
            error_exec_variable(SYMBOL_DOESNT_EXIST, line_num, word_pointer, filename);
          }
          
          /*External not allowed*/
          else if(active_symbol -> type == EXTERN_TYPE) {
            error_flag = 1;
            error_exec_variable(LABEL_IS_EXTERN, line_num, word_pointer, filename);
          }
        
          /*All is valid, adding the (current - symbol address) to the machine code, adding to the immed field (TWO BYTES)*/
          else {
            adjust_code_image(code_image, current_address, TWO_BYTES, (active_symbol -> memory_address) - current_address);
          }
        
      }
      
      /*J type, jmp,call,la*/
      if(active_instruction -> opcode >= JMP_OPCODE && active_instruction -> opcode <= CALL_OPCODE) {
        
        /*Grabbing the word after the instruction and checking if its a symbol*/
        word_pointer = strtok(NULL, " \r\n\t,");

        
        /*If jmp case and register we took care of it in the first pass*/
        if(active_instruction -> opcode == JMP_OPCODE && is_register(word_pointer)) {
          current_address += FOUR_BYTES;
          continue;
        }
        
        /*Validating symbol existence*/
        active_symbol = was_symbol_declared(symbol_head, word_pointer);
          
        /*Not declared*/
        if(active_symbol == NULL) {
          error_flag = 1;
          error_exec_variable(SYMBOL_DOESNT_EXIST, line_num, word_pointer, filename);/*Must be declared*/
          continue;
        }
          
        /*Incase of external we do nothing since its slot is already filled with 0s*/
        /*We add to it to the External_Node linked list for the file creation phase*/
        if(active_symbol -> type == EXTERN_TYPE) {
          
          add_extern_node(extern_head, extern_tail, current_address, active_symbol -> symbol_name, line_num, filename);
        }
        /*Not external we can add to the code image*/
        else if(active_symbol -> type != EXTERN_TYPE) {
          
          /*Adding to the address field(THREE BYTES)*/
          J_adjust_code_image(code_image, current_address, THREE_BYTES, active_symbol -> memory_address);
        }
      
      }
      current_address += FOUR_BYTES;/*Next memory slot*/
      continue;
    }
  }
  
  fclose(from_ptr);
  
  if(error_flag == 1) {/*Incase of failure indicate and wont pass to the next phase*/
    return 0;
  }
  
  return 1;
}
