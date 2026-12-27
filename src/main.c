#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "globals.h"
#include "mcrohelpers.h"
#include "symboltable.h"
#include "errors.h"
#include "preassembler.h"
#include "firstpass.h"
#include "secondpass.h"
#include "utils.h"
#include "filecreator.h"

int main(int argc,char *argv[]) {
  int success,i;
  char *filename;
  Macro_Node *macro_head;
  Macro_Node *macro_tail;
  Symbol_Node *symbol_head;
  Symbol_Node *symbol_tail;
  Extern_Node *extern_head;
  Extern_Node *extern_tail;
  int ICF,DCF;
  unsigned char code_image[MAX_MEMORY] = {0};
  unsigned char data_image[MAX_MEMORY] = {0};
  
  /*Checking if file names were entered*/
  if(argc < MIN_ARGS) {
    return 0;
  }
  
  for(i=1;i<argc;i++) {
  
    /*Initializing the data*/
    macro_head = NULL;
    macro_tail = NULL;
    symbol_head = NULL;
    symbol_tail = NULL;
    extern_head = NULL;
    extern_tail = NULL;
    ICF = 0;
    DCF = 0;
    memset(code_image,0,MAX_MEMORY);
    memset(data_image,0,MAX_MEMORY);
    
    /*Getting the filename ignoring spaces and tabs*/
    space_remover(argv[i]);
    
    /*Checking whether the input file is in a valid format*/
    if(!valid_suffix(argv[i],AS)) {
      error_exec_system(FORMAT,argv[i]);
      continue;
    }
    
    filename = (char *)malloc(strlen(argv[i]) + 1);/*Dynamically allocating size +1 for '\0'*/
     
    /*Memory allocation error*/
    if(filename == NULL) {
      error_exec_general(MEMORY);
      continue;
    }
    
    /*Saving the input name into filename with .am format*/
    replace_suffix(argv[i],AM,filename);
    
    success = preassembler_exec(argv[i], filename, &macro_head, &macro_tail);/*We pass argv[i] here instead of filename because there is no point to strcpy then pass filename*/
    
    /*Preassembler was successful*/
    if(success) {
    
      success = firstpass_exec(filename, macro_head, &symbol_head, &symbol_tail, code_image, data_image, &ICF, &DCF);
      
      /*First pass went smoothly*/
      if(success) {
        
        success = secondpass_exec(filename, symbol_head, symbol_tail, &extern_head, &extern_tail, code_image, data_image, &ICF, &DCF);
        
        /*Only left to print the files*/
        if(success) {
          
          creation_of_files(filename, ICF, DCF, symbol_head, code_image, data_image, extern_head);
        }
      }
    }
  
  /*Free all the allocations*/
  free_macro_table(macro_head);
  free_symbol_table(symbol_head);
  free_extern_table(extern_head);
  free(filename);
  }
  
  return 0;
}
