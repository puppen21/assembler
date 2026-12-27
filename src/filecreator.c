#include <stdlib.h>
#include <stdio.h>
#include "filecreator.h"
#include "utils.h"
#include "globals.h"
#include "errors.h"

int create_ob_file(char *filename, int ICF, int DCF, Symbol_Node *symbol_head, unsigned char *code_image ,unsigned char *data_image) {
  FILE* to_ptr;
  char *ob_file;
  int i,j;
  int current_address = IC_INITIAL_ADDRESS;
  
  ob_file = (char *)malloc(strlen(filename) + 1);/*Length of filename + 1 for NULL terminator*/
  
  replace_suffix(filename,OB,ob_file);
  
  /*Creating new .ob file*/
  if((to_ptr = fopen(ob_file,"w"))==NULL) {/*If unable to create file free memory of the filename*/
    error_exec_system(CREATE, ob_file);
    free(ob_file);
    return 0;
  } 
  
  /*First line print*/
  fprintf(to_ptr, "     %d %d\n", ICF-IC_INITIAL_ADDRESS, DCF);
  
  /*Printing the code image in the requested format*/
  for(i = IC_INITIAL_ADDRESS; i < ICF; i+=FOUR_BYTES)  {
  
    fprintf(to_ptr, "%04d %02X %02X %02X %02X\n", current_address, code_image[i], code_image[i+OFFSET_SECOND_ADDRESS], code_image[i+OFFSET_THIRD_ADDRESS], code_image[i+OFFSET_FOURTH_ADDRESS]);
    current_address += FOUR_BYTES;/*Next address*/
  }
  
  /*Printing the data image in the requested format*/
  for(i = 0; i < DCF; i+=FOUR_BYTES)  {
  
    fprintf(to_ptr, "%04d", current_address);
    
    /*If we reached the end we will stop*/
    for(j = 0;j <= OFFSET_FOURTH_ADDRESS; j++) {
      if(i + j >= DCF) {/*Exceeded*/
        break;
      }
      fprintf(to_ptr, " %02X", data_image[i+j]);
    }
    
    fprintf(to_ptr, "\n");/*New line*/
    current_address += FOUR_BYTES;/*Next address*/
  }
  
  
  fclose(to_ptr);
  free(ob_file);
  return 1;
}

int create_ent_file(char *filename, Symbol_Node *symbol_head) {
  char *ent_file = (char *)malloc(strlen(filename) + 2);/*Length of filename + 1 for NULL terminator, + 1 for extra t letter*/
  Symbol_Node *current_symbol = symbol_head;
  FILE* to_ptr;
  int file_created = 0;
  
  replace_suffix(filename,ENT,ent_file);
  
  while(current_symbol != NULL) {
    if(current_symbol -> is_entry == 1) {/*There is entry declaration, will create the file*/
      
      if(file_created == 0) {/*Was not created*/
      
        /*Creating new .ent file*/
        if((to_ptr = fopen(ent_file,"w"))==NULL) {/*If unable to create file free memory of the filename*/
          error_exec_system(CREATE, ent_file);
          free(ent_file);
          return 0;
        }
        
        file_created = 1;/*Flag*/
      }
      
      /*Add the contents*/
      fprintf(to_ptr, "%s %04d\n", current_symbol -> symbol_name, current_symbol -> memory_address);
    }
    
    current_symbol = current_symbol -> next;/*Advancing*/
  }
  
  if(file_created == 1) {/*If opened a file need to close it*/
    fclose(to_ptr);
  }
  
  free(ent_file);
  return 1;
}

int create_ext_file(char *filename, Extern_Node *extern_head) {
  char *ext_file = (char *)malloc(strlen(filename) + 2);/*Length of filename + 1 for NULL terminator, + 1 for extra t letter*/
  Extern_Node *current_symbol = extern_head;
  FILE* to_ptr;
  int file_created = 0;
  
  replace_suffix(filename,EXT,ext_file);
  
  if(current_symbol != NULL) {/*Means there is at least 1 external call, creating file*/
  
    file_created = 1;/*Flag*/
    
    if((to_ptr = fopen(ext_file,"w"))==NULL) {/*If unable to create file free memory of the filename*/
      error_exec_system(CREATE, ext_file);
      free(ext_file);
      return 0;
    }
    
    while(current_symbol != NULL) {/*Printing in to the file*/
      fprintf(to_ptr, "%s %04d\n", current_symbol -> symbol_name, current_symbol -> memory_address);
      
      current_symbol = current_symbol -> next;/*Next extern call*/
    }
    
  }
  
  if(file_created == 1) {/*If created close the file*/
    fclose(to_ptr);
  }
  
  free(ext_file);/*Free filename*/
  return 1;
}

int creation_of_files(char *filename, int ICF, int DCF, Symbol_Node *symbol_head, unsigned char *code_image, unsigned char *data_image, Extern_Node *extern_head) {
  
  /*If all files creation is successful*/
  if(create_ob_file(filename, ICF, DCF, symbol_head, code_image, data_image) && create_ent_file(filename, symbol_head) && create_ext_file(filename, extern_head)) {
    return 1;
  }
  else {/*Something went wrong in the creation*/
    return 0;
  }
}
