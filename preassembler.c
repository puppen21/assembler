#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "preassembler.h"
#include "globals.h"
#include "errors.h"
#include "utils.h"

int preassembler_exec(char *filename_as ,char *filename_am, Macro_Node **macro_head, Macro_Node **macro_tail) {
  Macro_Node *current_macro;/*Will be used to keep track of the active macro when we want to manipulate*/
  char *word_pointer;
  FILE* from_ptr;/*Reading file*/
  FILE* to_ptr;/*Writing file*/
  int is_inside_macro = 0;
  int error_flag = 0;
  int line_num = 0;/*Will be used to keep track of line number to pop out errors*/
  char line[MAX_LINE_LEN];
  char line_placeholder[MAX_LINE_LEN];/*Required to manipulate the original line*/
  char *am_file = filename_am;
  char *as_file = filename_as;
  
  /*File openings*/
  if((from_ptr = fopen(as_file,"r"))==NULL) {/*Error*/
    error_exec_system(OPEN, as_file);
    return 0;
  }
  
  if((to_ptr = fopen(am_file,"w"))==NULL) {/*Error*/
      error_exec_system(CREATE, am_file);
      fclose(from_ptr);/*Got an error so closing the original file*/
      return 0;
  } 
  
  /*Going through the file*/
  while(get_line(line,from_ptr)) {
    line_num++;/*New line*/
    
    if(!max_line_length(line)) {/*Exceeded maximum length*/
      error_exec_line(LENGTH, line_num, as_file);
      error_flag = 1;
      continue;
    }
      
    strcpy(line_placeholder,line);/*Copying line into a placeholder in order to manipulate the placeholder*/
    word_pointer = strtok(line_placeholder, " \r\t\n");/*Getting the first word of the line*/
    
    if(is_inside_macro == 1) {/*We are inside a macro declaration*/
      if((word_pointer!=NULL) && (strcmp(word_pointer,"mcroend"))==0) {/*Not a blank line and a mcroend is declared*/
        word_pointer = strtok(NULL," \r\t\n");/*Checking whether there is extra text after mcroend*/
        if(word_pointer == NULL) {/*No extra text*/
          is_inside_macro = 0;
          continue;
            
        } else {/*Extra text*/
          error_exec_line(EXTRA_TEXT, line_num, as_file);
          error_flag = 1;
          is_inside_macro = 0;
          continue;
        }
          
          
      } else {/*not mcroend*/
        add_line_to_macro(line,current_macro, line_num, as_file);/*Line is valid and will be assigned to the macro*/
        continue;
      }
    }/*Out of the macro declaration check*/
    
      
    if(word_pointer==NULL) {/*Blank line*/
      if((write_line(line,to_ptr,am_file))==0) {/*Ran into problem writing the line*/
        error_flag = 1;
      }
        
    } else if((strcmp(word_pointer,"mcro"))==0) {/*The first word is a macro declaration*/
        if((current_macro = macro_define(macro_head, macro_tail, line_num, as_file))!=NULL) {/*Successfully verified the integrity of the line and assigning a pointer to the macro in the macro table*/
          is_inside_macro = 1;
          continue;
        } else {
          error_flag = 1;
          continue;
        }
          
    } else if((current_macro = was_macro_declared(*macro_head,word_pointer))!=NULL) {/*The line is a macro call, parsing the called macro*/
        if((macro_writer(current_macro,to_ptr,am_file))==0) {/*Ran into problem writing the line*/
          error_flag = 1;
        }
        /*macro_writer is gonna write the line using write_line if its valid*/
        
    } else {/*Not a macro declaration, not a macro call, not a blank line, normal valid line*/
      if((write_line(line,to_ptr,am_file))==0) {/*Ran into problem writing the line*/
        error_flag = 1;
      }
    }
  }/*End of while loop*/
  
  /*Closing all files*/
  fclose(from_ptr);
  fclose(to_ptr); 
  
  if(error_flag == 1) {/*If we ran into a problem during this phase we will delete the created am_file*/
    file_remover(am_file);
    return 0;
    }
    
  return 1;
}
  


