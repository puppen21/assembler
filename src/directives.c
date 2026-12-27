#include <stdlib.h>
#include "directives.h"
#include "utils.h"
#include "errors.h"
#include "bitwise_ops.h"
#include "globals.h"

/*All possible directives*/
const char *directives[] = {
".dh",".dw",".db",".asciz",".entry",".extern"};

const char *is_word_directive(char word[]) {
  int i;
  
  for(i=0;i<DIRECTIVES_NUM;i++) {
    if((strcmp(word,directives[i]+1))==0) {/*Name is a directive name without dot*/
      return directives[i];
    }
    
    if((strcmp(word,directives[i]))==0) {/*Name is a directive name with dot*/
      return directives[i];
    }
  }
  
  return NULL;/*Not found*/
}

int calc_byte_size(char directive[]) {
  int byte_size;

  /*Next few lines are to decide the size byte we need to store, according to the project manual*/
  if((strcmp(directive,".db") == 0)) {
    byte_size = ONE_BYTE;
  }
    
  if((strcmp(directive,".dh") == 0)) {
    byte_size = TWO_BYTES;
  }
    
  if((strcmp(directive,".dw") == 0)) {
    byte_size = FOUR_BYTES;
  }
    
  return byte_size;
}

int add_asciz_to_image(unsigned char *data_image, int *DC, char *p_start) {
  while(*p_start!='\0') {/*Progressing through the string till NULL terminator*/
    data_image[*DC] = *p_start;/*Grabbing the char ASCII value*/
    *DC = *DC + 1;/*Incrementing by 1 for each letter*/
    p_start++;
  }
    
  /*Null terminator is the last char, incrementing DC and adding to the data_image*/
  data_image[*DC] = '\0';
  *DC = *DC + 1;
  return 1;
}

int directive_syntax(Symbol_Node **symbol_head, Symbol_Node **symbol_tail, Macro_Node *macro_head,char directive[], int line_num, unsigned char *data_image, int *DC, char *filename) {
  char *label_name;
  char *extra_text,*next_param,*asciz_string;
  int byte_size;
  long num;
  
  /*If the directive is extern or entry(label and extra text check)*/
  if((strcmp(directive,".extern") == 0) || (strcmp(directive,".entry")==0)) {
    label_name = strtok(NULL," \r\t\n");
    extra_text = strtok(NULL," \r\t\n");
    
    /*No label after extern declaration*/
    if(label_name == NULL) {
      error_exec_line(MISSING_PARAMETER, line_num, filename);
      return 0;
    }
    
    /*Extra text after the label*/
    if(extra_text != NULL) {
      error_exec_line(EXTRA_TEXT, line_num, filename);
      return 0;
    }
    
    /*If entry ignore*/
    if((strcmp(directive,".entry") == 0)) {
      return 1;
    }
    
    /*If not entry its extern, need to check if declared and syntax*/
    if((is_label_valid(*symbol_head, macro_head, label_name, line_num, filename)) == 0) {
      return 0;
    }
      
    /*Valid extern and label declaration, will add to the table*/
    add_symbol(symbol_head, symbol_tail, label_name, 0, EXTERN_TYPE, line_num, filename);
    return 1;
    
  }
  
  /*Now all directives require at least 1 parameter*/
  
  /*Data storage except for asciz(similar syntax)*/
  if((strcmp(directive,".db") == 0) || (strcmp(directive,".dh")==0) || (strcmp(directive,".dw")==0)) {
    
    
    /*Getting the first param after the directive name*/
    next_param = strtok(NULL," \r\t\n,");
    if(next_param == NULL) {
      error_exec_line(MISSING_PARAMETER, line_num, filename);
      return 0;
    }
    
    /*Deciding byte size*/
    byte_size = calc_byte_size(directive);

    
    while(next_param != NULL) {
      if(!is_valid_num(next_param)) {/*Not a valid num*/
        error_exec_variable(INVALID_TYPE, line_num, next_param, filename);
        return 0;
      }
      
      /*Saving the input as long*/
      num = atol(next_param);
      
      /*Must not exceed the maximum byte size value*/
      if(!is_in_range(num, byte_size, line_num, filename)) {
        return 0;
      }
      
      /*Passed all validation checks*/
      add_to_data_image(data_image, DC, byte_size, num);
      next_param = strtok(NULL," \r\t\n,");/*Next param*/
    }
  }
  
  /*Can only be .asciz*/
  else {
  
    /*Paramter check*/
    next_param = strtok(NULL,"\n");
    if(next_param == NULL) {
      error_exec_line(MISSING_PARAMETER, line_num, filename);
      return 0;
    }
    
    
    asciz_string = is_valid_asicz_str(next_param, line_num, filename);
    if(asciz_string == NULL) {/*Not a valid string*/
      return 0;
    }
    
    /*All is valid, adding to image code*/
    add_asciz_to_image(data_image, DC, asciz_string);
  }
  return 1;
}
  
