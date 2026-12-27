#ifndef PREASSEMBLER_H
#define PREASSEMBLER_H
#include "mcrohelpers.h"


/**
* preassembler_exec is the main function for the preassembler, will receive the filename and call all relevant functions
* @param filename_as - filename in .as format
* @param filename_am - filename in .am format
* @param macro_head - a double pointer to the head of the linked list(double because we will manipulate it)
* @param macro_tail - a double pointer to the end of the linked list(double because we will manipulate it)
* @return will return 1 on success, 0 on error
*/
int preassembler_exec(char *filename_as, char *filename_am, Macro_Node **macro_head, Macro_Node **macro_tail);

#endif
