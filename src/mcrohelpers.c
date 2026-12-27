#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mcrohelpers.h"
#include "errors.h"
#include "utils.h"

Macro_Node* macro_adder(Macro_Node **macro_head,Macro_Node **macro_tail,char macro[],int line_num, char *filename) {
  Macro_Node *new_macro = (Macro_Node*)malloc(sizeof(Macro_Node));/*Creating the node and allocating storage*/
  
  if(new_macro == NULL) {/*Error allocating memory*/
    error_exec_line(MEMORY, line_num, filename);
    return NULL;
  }
  
  /*Managed to allocate memory for the new node, will begin assigning values:*/
  strcpy(new_macro -> macro_name, macro);
  new_macro -> next = NULL;/*Will be added to the bottom of the list then no node will follow*/
  new_macro -> head_line = NULL;
  new_macro -> tail_line = NULL;
  
  if((*macro_head) == NULL) {/*If its the first macro added*/
    *macro_head = new_macro;/*The first and last macro are the same one*/
    *macro_tail = new_macro;
    
  } else {/*Not the first macro added*/
    (*macro_tail) -> next = new_macro;/*The one before the new macro will be pointing at the new macro*/
    (*macro_tail) = new_macro;/*The new tail macro is new_macro*/
  }
  return new_macro;
}

Macro_Node* was_macro_declared(Macro_Node *macro_head,char macro[]) {
  Macro_Node *current_macro = macro_head;/*Pointing at the head*/
  while(current_macro!=NULL) {/*Looping*/
    if((strcmp(current_macro->macro_name,macro)==0)) {/*If we found a matching macro name in our macro table return a pointer to the macro*/
      return current_macro;
      }
    current_macro = current_macro -> next;/*Next node*/
    }
  return NULL;/*Not found*/
}

/*Will check that both the syntax is OK and that the macro was not declared*/
int is_macro_valid(Macro_Node *macro_head,char macro[], int line_num, char *filename) {
    
    /*found the macro in the macro table*/
    if((was_macro_declared(macro_head,macro))!=NULL) {
      error_exec_variable(ALREADY_DECLARED, line_num, macro, filename);
      return 0;
    }
    
    /*Not a valid macro syntax*/
    if(is_syntax_valid(macro,1) == 0) {/*Invalid syntax*/
      error_exec_variable(INVALID_SYNTAX, line_num, macro, filename);
      return 0;
    }
    
    if(is_syntax_valid(macro,1) == -1) {/*Reserved word*/
      error_exec_variable(RESERVED_WORD, line_num, macro, filename);
      return 0;
    }
    
    /*Not declared before and valid syntax*/
    return 1;
}

Macro_Node* macro_define(Macro_Node **macro_head,Macro_Node **macro_tail,int line_num, char *filename) {
  char *word_pointer;
  char *extra;
  word_pointer = strtok(NULL," \r\t\n");/*Grabbing 2nd word after the macro delcaration*/
  
  if(word_pointer == NULL) {/*No macroname after macro*/
    error_exec_line(MISSING_PARAMETER, line_num, filename);
    return NULL;
    }
    
    extra = strtok(NULL," \r\t\n");/*Checking for extra text*/
    
    if(extra!=NULL) {/*There is extra text*/
      error_exec_line(EXTRA_TEXT, line_num, filename);
      return NULL;
      
    } else if(is_macro_valid(*macro_head, word_pointer, line_num, filename)==0) {/*Macro name is not valid*/
        return NULL;
      
    } else {/*All the checks passed! we can add the macro to the macro table*/
        return(macro_adder(macro_head, macro_tail,word_pointer, line_num, filename));
    }
}

Line_Node* add_line_to_macro(char input_line[],Macro_Node* macro, int line_num, char *filename) {/*Function which will add each line to the macro table, using linked list*/

  Line_Node *new_line = (Line_Node*)malloc(sizeof(Line_Node));/*Creating the node and allocating storage*/
  
  if(new_line == NULL) {/*Error allocating memory*/
    error_exec_line(MEMORY,line_num, filename);
    return NULL;
  }
  
  strcpy((new_line -> line),input_line);/*Assigning the input line into the new node*/
  new_line -> next = NULL;/*Since its a new added line it will be added to the bottom of the list*/
  
  if((macro -> head_line) == NULL) {/*If its the first line added*/
    macro -> head_line = new_line;/*The first and last line are the same one*/
    macro -> tail_line = new_line;
    
  } else {/*Not the first line added*/
    macro -> tail_line -> next = new_line;/*The one before the new line will be pointing at the new line*/
    macro -> tail_line = new_line;/*The new tail line is new line*/
  }
  return new_line;
}

int macro_writer(Macro_Node *current_macro,FILE* to_ptr,char file_name[]) {/*Copying the macro's contents into the new file*/

  Line_Node *line_pointer = current_macro -> head_line;/*Pointing at the first line of the macro*/
  
  while(line_pointer!=NULL) {
    
    if((write_line(line_pointer -> line,to_ptr,file_name))==0) {/*Problem writing the line*/
      return 0;
    }
    
    /*Else all is OK and gonna grab the next line*/
    line_pointer = line_pointer -> next;
  }
  return 1;
}

int free_macro_table(Macro_Node *macro_head) {
  Macro_Node *current_macro = macro_head;
  Macro_Node *temp_macro = current_macro;
  
  Line_Node *current_line;
  Line_Node *temp_line;
  
  while(current_macro != NULL) {/*Looping through the macro linked list*/
    current_line = current_macro -> head_line;
    
    while(current_line != NULL) {/*Looping through the saved lines in each macro and freeing them*/
      temp_line = current_line;/*Pointer that will allow us to free*/
      current_line = current_line -> next;/*Getting the next line before freeing*/
      free(temp_line);
    }
    
  /*Same process for the macro node linked list as the inner loop*/
  temp_macro = current_macro;
  current_macro = current_macro -> next;
  free(temp_macro);
  }
  return 1;
}
