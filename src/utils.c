#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "utils.h"
#include "errors.h"
#include "globals.h"
#include "instructions.h"
#include "directives.h"

int valid_suffix(char *filename,char *suffix) {/*Checking whether the file is in the correct format*/
  size_t filename_length = strlen(filename);
  size_t suffix_length = strlen(suffix);
  
  if(suffix_length > filename_length) { /*For safety*/
    return 0;
  }
  
  if (strcmp(filename + (filename_length - suffix_length),suffix)==0) {/*The format is valid*/
    return 1;
  }/*Not the correct format*/
  return 0;
}


int replace_suffix(char *file,char *suffix,char *new_file) {
  int i;
  char *ptr;
  int base_size;
  size_t suffix_size = strlen(suffix);
  ptr = strrchr(file,'.');/*Grabbing the last show of . in the filename*/
  
  base_size = ptr - file;/*Size of the string without the suffix*/
  for(i=0;i<base_size;i++) {/*Iterating to reach the .*/
    new_file[i] = file[i];
  }
  
  for(i=0; i<suffix_size; i++) {/*Inserting the suffix*/
    new_file[base_size+i] = suffix[i];
  }
  
  new_file[base_size+suffix_size] = '\0';/*Null terminator*/
  return 1;
}

int space_remover(char *object) {
  int i = 0;
  int j = 0;
  
  while(object[i]!='\0') {/*Incrementing i till reaching a character, when reaching a character move the char from the i index to the j index and increment j*/
    if(!isspace(object[i])) {/*If not pointing at a space move it to the j spot*/
      object[j] = object[i];
      j++;
      }
    i++;
    }
    object[j] = '\0';/*Null terminator, last j index is also the last index of the word without spaces*/
  return 1;
}

int max_line_length(char line[]) {
  size_t line_len = strlen(line);
  
  if((line_len == MAX_LINE_LEN-1) && (line[line_len-1]!='\n')) {/*If the length of the line is 81(maximum number of chars allowed including '\0') and the last char is not a newline it means the line exceeded 80 chars*/
    return 0;
  }
  return 1;
}

int get_line(char line[],FILE* fptr) {
  if(fgets(line,MAX_LINE_LEN,fptr)==NULL)/*Storing the input and validating that it exists, if null means we reached end of file*/ {
    return 0;
  } else {
    return 1;
  }
}
  
int write_line(char line[], FILE* fptr, char filename[]) {
  if(fputs(line,fptr)==EOF) {/*Means got an error writing*/
    error_exec_system(WRITE, filename);
    return 0;
  } else {
    return 1;
  }
}

int file_remover(char filename[]) {
  if((remove(filename))!=0) {/*Error deleting*/
    error_exec_system(DELETE, filename);
    return 0;
  }
  return 1;
}

int commas(char *line, int label_flag) {
    int i = 0,j = 0;
    int word_count = 0,comma_count = 0;
    int word_flag = 0;
    
    /*Need 2 words (Inst, Params) or 3 words (Label, Inst, Params)*/
    int required_words = (label_flag==1) ? THREE_PARAMETERS : TWO_PARAMETERS; 

    /*Looping through the line*/
    for (i = 0; line[i] != '\0'; i++) {
        
      /*Count words (ignoring spaces and commas)*/
      if (!isspace(line[i]) && line[i] != ',') {
      
        if (word_flag == 0) {/*In word flag turned on, increment word count*/
          word_count++;
          word_flag = 1;/*Flag*/
          }
          
      } else {/*Space or comma*/
          word_flag = 0; 
        }

        /*Found a comma*/
        if (line[i] == ',') {
          comma_count++; /*Keep track of total commas*/
            
          /*Comma is before the first parameter*/
          if (word_count < required_words) {
            return 0; 
          }

          /*Double or trailing comma*/
          j = i + 1;
          while (isspace(line[j])) {/*Skipping spaces*/
            j++; 
          }
            
          if (line[j] == ',') { 
            return 0;  /*Double comma*/
          }
          
          if (line[j] == '\0') {
            return 0; /*Trailing comma*/
          }
        }
    }
    
    /*Checking if there are enough commas to separate the params*/
    if (word_count >= required_words) {
        if (comma_count != (word_count - required_words)) {
            return 0; /*Missing a comma between parameters*/
        }
    }
    
return 1; 
}

char* is_valid_asicz_str(char *parameter,int line_num, char *filename) {
  char *p_start, *p_end, *extra_text;
  
  p_start = strchr(parameter, '"');
  if(p_start == NULL) {/*Didnt find any " after the asciz call*/
    error_exec_line(MISSING_QUOTES, line_num, filename);
    return NULL;
  }
    
  /*Checking whether there is something between asciz and the string*/
  for(extra_text=parameter; extra_text<p_start; extra_text++) {
    if(!isspace(*extra_text)) {/*Found something other than space*/
      error_exec_line(INVALID_SYNTAX, line_num, filename);
      return NULL;
    }
  }
    
  p_end = strchr(p_start+1,'"');
  if(p_end == NULL) {/*Didnt find any closing "*/
    error_exec_line(MISSING_QUOTES, line_num, filename);
    return NULL;
  }
    
  /*Checking whether there is extra text after the closing "*/
  for(extra_text=p_end+1; *extra_text!='\0'; extra_text++) {
    if(!isspace(*extra_text)) {
      error_exec_line(EXTRA_TEXT, line_num, filename);
      return NULL;
    }
  }
  /*All is valid returning a pointer after the first "*/
  *p_end = '\0';/*Replacing the end " with a null terminator for a simpler loop when adding to data image*/
  return p_start + 1;
}

/*Expecting parameters to be seperated with commas*/
int param_count(char *params[],int maximum_params) {
  int count = 0;
  char *token = strtok(NULL, " \r\t\n,");/*First parameter*/
  
  while(token != NULL) {
  
    if(count < maximum_params) {/*Still within acceptable range*/
      params[count] = token;
    }
    
    count++;
    token = strtok(NULL, " \r\t\n,");/*Next parameter*/
  }
  return count;
}

int is_register(char reg[]) {
  int i = 0;
  int reg_num;
  
  if(reg[i] != '$') {/*First letter must be $*/
    return 0;
  }
  
  if(reg[i+1] == '\0') {/*Empty after the register call*/
    return 0;
  }
  
  i++;
  while(reg[i] != '\0') {
    if(!isdigit(reg[i])) {/*A letter is not a digit*/
      return 0;
    }
    i++;
  }
  /*At index 0 is $*/
  reg_num = atoi(&reg[1]);
  
  /*Not a possible register*/
  if(reg_num>MAX_REGISTER || reg_num < MIN_REGISTER) {
    return 0;
  }
  
  return 1;/*All is well*/
}

int is_valid_num(char num[]) {
  int i = 0;
  
  if(num[i] == '+' || num[i] == '-') {/*Could be a + or a -*/
    i++;
    
    if(num[i] == '\0') {/*Empty after the -\+*/
      return 0;
    }
  }
   
  while(num[i] != '\0') {
    if(!isdigit(num[i])) {/*Not a digit*/
      return 0;
    }
    i++;
  }
  return 1;/*All valid*/
}

int is_label(char name[]) {
  size_t len = strlen(name);

  /*Last letter : thus label*/
  if(len > 0 && name[len - 1] == ':') {
    return 1;
  }
  
  /*Not a label*/
  return 0;
}

Line_Type line_type(char *current_word) {
  
  /*Comment line*/
  if(current_word[0] == ';') {
    return COMMENT_LINE;
  }
  
  /*Instruction found*/
  if((is_word_instruction(current_word))!=NULL) {
    return INST_LINE;
  }
    
  /*Directive found*/  
  if(current_word[0] == '.' && (is_word_directive(current_word))!=NULL) {
    return DIR_LINE;
  }
  
  else {
    return ERROR_404;/*If none of the previous were matched something is wrong*/
  }
}

/*A function to check whether a name is a reserved word declaration integrity*/
int is_syntax_valid(char parameter[], int is_macro) {
    int i;
    
    /*For error printing I labeled the return value*/
    
    /*First character must be alphabetic*/
    if(!isalpha(parameter[0])) {
      return 0;
    }
    
    /*Found the name as a reserved word*/
    if((is_word_instruction(parameter))!=NULL || (is_word_directive(parameter))!=NULL) {
      return -1;
    }
    
    if (strcmp(parameter,"mcro") == 0 || strcmp(parameter,"mcroend") == 0) {
      return -1; 
    }
    
    /*If its a macro _ are allowed, label not allowed, both cases cant have a digit*/
    for(i=0;parameter[i]!='\0';i++) {
      if(is_macro) {
        if(!isalnum(parameter[i]) && parameter[i] != '_') {
          return 0;
        }
      }else {
        if(!isalnum(parameter[i])) {
          return 0;
        }
      }
    }
  /*Valid*/
  return 1;
}
