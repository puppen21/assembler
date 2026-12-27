#include "errors.h"

int error_exec_general(const char error_type[]) {
  printf("Error occured: %s \n",error_type);
  return 0;
}

int error_exec_system(const char error_type[],char *filename) {/*Function to print out system related errors(open, save, create etc..)*/
  printf("Error at file: %s\n%s\n",filename, error_type);
  return 0;
}
  
int error_exec_line(const char error_type[],int line_num, char *filename) {/*Line related error*/
  printf("Error at file %s at line: %d\n%s\n", filename, line_num, error_type);
  return 0;
}
  
int error_exec_variable(const char error_type[], int line_num, char name[], char *filename) {/*Declaration and names related errors*/
  printf("Error at file %s at line: %d\n%s: %s\n", filename, line_num, error_type, name);
  return 0;
}

int error_exec_num(const char error_type[], int line_num, long val, char *filename) {/*Numbers related error*/
  printf("Error at file %s at line: %d\n%s: %ld\n", filename ,line_num, error_type, val);
  return 0;
}

int error_exec_bounds(int line_num, long val, long min_size, long max_size, char *filename) {/*Range related errors*/
  printf("Error at file %s at line: %d\n%ld is out of range. Range allowed: [%ld - %ld]\n", filename, line_num, val, min_size, max_size);
  return 0;
}
