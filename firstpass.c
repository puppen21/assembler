#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "globals.h"
#include "firstpass.h"
#include "instructions.h"
#include "utils.h"
#include "errors.h"
#include "directives.h"

int firstpass_exec(char *filename, Macro_Node *macro_head, Symbol_Node **symbol_head, Symbol_Node **symbol_tail, unsigned char *code_image, unsigned char *data_image, int *ICF, int *DCF) {
  char line[MAX_LINE_LEN];
  char line_placeholder[MAX_LINE_LEN];
  FILE* from_ptr;
  int error_flag = 0;
  char *word_pointer;
  int line_num = 0;
  Line_Type linetype;
  int IC= IC_INITIAL_ADDRESS;
  int DC=0;
  const Instruction *operator_name = NULL;
  int param_num;
  char *parameters[MAX_INST_PARAMS];
  int label_flag = 0;
  char label_name[MAX_SYMBOL_SIZE];
  
  /*Opening the input file and if unable will pop an error*/
  if((from_ptr = fopen(filename,"r"))==NULL) {
    error_exec_system(OPEN, filename);
    return 0;
  }
  
  /*Reading the lines from the file*/
  while(get_line(line,from_ptr)!=0) {
    label_flag = 0;/*Resetting*/
    line_num++;/*Incrementing*/
    
    strcpy(line_placeholder, line);/*Saving into placeholder*/
    word_pointer = strtok(line_placeholder, " \r\t\n");/*First word*/
    
    /*Blank line*/
    if(word_pointer == NULL) {
      continue;
    }
    
    /*Label found*/
    if(is_label(word_pointer)) {
      label_flag = 1;
      
      /*Grabbing the label name and removing the colon*/
      strcpy(label_name, word_pointer);
      label_name[strlen(label_name) - 1] = '\0';
       
      /*Validating label name*/ 
      if(is_label_valid(*symbol_head, macro_head, label_name, line_num, filename) == 0) {
        error_flag = 1;/*Not valid*/
        continue;
      }
      
      /*If all is valid and its a label, grabbing the second word which should be operator*/
      word_pointer = strtok(NULL, " \r\t\n");
      
      /*Nothing after label declaration*/
      if(word_pointer == NULL) {
        error_exec_line(INVALID_LABEL, line_num, filename);
        error_flag = 1;
        continue;
      }
    }
    
    /*Figuring out the line type*/
    linetype = line_type(word_pointer);
    
    switch(linetype) {
      
      /*Skip comment line*/
      case COMMENT_LINE:
        continue;
        
      /*Not a blank,error,directive,instruction*/  
      case ERROR_404:
        error_exec_variable(INVALID_COMMAND, line_num, word_pointer,filename);
        error_flag = 1;
        continue;
        
      case INST_LINE:/*Instruction*/
      
        /*Invalid comma placement*/      
        if(commas(line,label_flag) == 0) {
          error_exec_line(COMMAS, line_num, filename);
          error_flag = 1;
          continue;
        }
        
        /*Grabbing operator name and parameters*/
        operator_name = is_word_instruction(word_pointer);
        
        param_num = param_count(parameters, MAX_INST_PARAMS);/*Storing into parameters*/
        
        /*Adding the label to the symbol table and resetting the flag*/  
        if(label_flag==1) {
          add_symbol(symbol_head, symbol_tail, label_name, IC, CODE_TYPE, line_num, filename);
        }
          
        if (instruction_syntax(operator_name, param_num, parameters, line_num, code_image, &IC, filename) == 0) {/*Some mismatch was found*/
          error_flag = 1;
          continue;
        }
          
          break;
            
      case DIR_LINE:/*Directive*/
      
        /* If there are parameters required*/
        if(strcmp(word_pointer, ".db") == 0 || strcmp(word_pointer, ".dh") == 0 || strcmp(word_pointer, ".dw") == 0) {
          /*Commas check*/
          if(commas(line,label_flag) == 0) {
            error_exec_line(COMMAS, line_num, filename);
            error_flag = 1;
            continue;
          }
        }
          
        /*Label and not entry\extern we will add it to the table*/
        if(label_flag==1) {
          if((strcmp(word_pointer,".entry")!=0) && (strcmp(word_pointer,".extern")!=0)) {
            add_symbol(symbol_head, symbol_tail, label_name, DC, DATA_TYPE, line_num, filename);
          }
        }
        
        /*Validating and adding*/
        if (directive_syntax(symbol_head, symbol_tail, macro_head, word_pointer, line_num, data_image, &DC, filename) == 0) {/*Some mismatch was found*/
          error_flag = 1;
          continue;
        }
        break;
      }
  }
  
  fclose(from_ptr);/*Closing the file*/
  
  if(error_flag==1) {
    return 0;
  }
  
  /*Final values*/
  *ICF = IC;
  *DCF = DC;
  
  update_symbol_table(*symbol_head,IC);/*Updating the data memory address in the symbol table with the ICF value*/
  return 1;
}
      
