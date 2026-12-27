#include <string.h>
#include <stdlib.h>
#include "symboltable.h"
#include "errors.h"

Symbol_Node* was_symbol_declared(Symbol_Node *symbol_head,char symbol[]) {
  Symbol_Node *current_symbol = symbol_head;/*Pointing at the head*/
  while(current_symbol!=NULL) {/*Looping*/
    if((strcmp(current_symbol->symbol_name,symbol)==0)) {/*If we found a matching macro name in our macro table return a pointer to the symbol*/
      return current_symbol;
      }
    current_symbol = current_symbol -> next;
    }
  return NULL;
}

/*Will check that both the syntax is good and that the label was not declared*/
int is_label_valid(Symbol_Node *symbol_head,Macro_Node *macro_head,char symbol[], int line_num, char *filename) {
    
    /*Declared as macro or label*/
    if((was_symbol_declared(symbol_head, symbol))!=NULL || was_macro_declared(macro_head, symbol) != NULL) {
      error_exec_variable(ALREADY_DECLARED, line_num, symbol, filename);
      return 0;
    }
    
    /*Not a valid symbol syntax*/
    if(is_syntax_valid(symbol,0) == 0) {
      error_exec_variable(INVALID_SYNTAX, line_num, symbol, filename);
      return 0;
    }
    
    /*Reserved word*/
    if(is_syntax_valid(symbol,0) == -1) {
      error_exec_variable(RESERVED_WORD, line_num, symbol, filename);
      return 0;
    }
    
    
    /*Not declared before and valid syntax*/
    return 1;
}

Symbol_Node* add_symbol(Symbol_Node **symbol_head,Symbol_Node **symbol_tail,char *name,int address,Symbol_Type type,int line_num, char *filename) {
  Symbol_Node *new_symbol = (Symbol_Node*)malloc(sizeof(Symbol_Node));/*Creating the node and allocating storage*/
  
  if(new_symbol == NULL) {/*Error allocating memory*/
    error_exec_line(MEMORY,line_num, filename);
    return NULL;
  }
  
  /*Managed to allocate memory for the new node, will begin assigning values:*/
  strcpy(new_symbol -> symbol_name,name);
  new_symbol -> next = NULL;/*Will be added to the bottom of the list then no node will follow*/
  new_symbol -> memory_address = address;
  new_symbol -> type = type;
  new_symbol -> is_entry = 0;
  
  if((*symbol_head) == NULL) {/*If its the first node added*/
    *symbol_head = new_symbol;/*The first and last node are the same one*/
    *symbol_tail = new_symbol;
    
  } else {/*Not the first line added*/
    (*symbol_tail) -> next = new_symbol;/*The one before the new line will be pointing at the new line*/
    (*symbol_tail) = new_symbol;/*The new tail node is new line*/
  }
  return new_symbol;
}

Extern_Node* add_extern_node(Extern_Node **extern_head, Extern_Node **extern_tail, int address, char *name, int line_num, char *filename) {
  Extern_Node *new_extern = (Extern_Node*)malloc(sizeof(Extern_Node));/*Creating the node and allocating storage*/
  
  if(new_extern == NULL) {/*Error allocating memory*/
    error_exec_line(MEMORY,line_num, filename);
    return NULL;
  }
  
  /*Managed to allocate memory for the new node, will begin assigning values:*/
  strcpy(new_extern -> symbol_name,name);
  new_extern -> next = NULL;/*Will be added to the bottom of the list then no node will follow*/
  new_extern -> memory_address = address;
  
  if((*extern_head) == NULL) {/*If its the first node added*/
    *extern_head = new_extern;/*The first and last node are the same one*/
    *extern_tail = new_extern;
    
  } else {/*Not the first line added*/
    (*extern_tail) -> next = new_extern;/*The one before the new line will be pointing at the new line*/
    (*extern_tail) = new_extern;/*The new tail line is new line*/
  }
  return new_extern;
}

int free_symbol_table(Symbol_Node *symbol_head) {
  Symbol_Node *current_symbol = symbol_head;
  Symbol_Node *temp_symbol = NULL;
  
  while(current_symbol!=NULL) {/*Looping till no more*/
    temp_symbol = current_symbol;/*Saving the current node*/
    current_symbol = current_symbol -> next;/*Next one*/
    free(temp_symbol);/*Freeing the current node*/
  }
  
  return 1;
}

int free_extern_table(Extern_Node *extern_head) {
  Extern_Node *current_symbol = extern_head;
  Extern_Node *temp_symbol = NULL;
  
  while(current_symbol!=NULL) {/*Looping till no more*/
    temp_symbol = current_symbol;/*Saving the current node*/
    current_symbol = current_symbol -> next;/*Next one*/
    free(temp_symbol);/*Freeing the current node*/
  }
  
  return 1;
}

/*Updating the data types real address*/
int update_symbol_table(Symbol_Node *symbol_head,int ICF) {
  Symbol_Node *curr_symbol = symbol_head;
  
  while(curr_symbol!=NULL) {/*Looping*/
    if(curr_symbol -> type == DATA_TYPE) {/*If data type needs to be updated with ICF*/
      curr_symbol -> memory_address += ICF;/*Updating*/
    }
    curr_symbol = curr_symbol -> next;/*Next symbol*/
  }
  return 1;
}
