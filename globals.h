/*A header file which will contain all prefixed data*/

#ifndef GLOBALS_H
#define GLOBALS_H

/*File suffixes*/
#define AS ".as"
#define AM ".am"
#define OB ".ob"
#define ENT ".ent"
#define EXT ".ext"

/*Sizes related*/
#define MAX_LINE_LEN 82 /*80 Chars + '\0' + '\n' */
#define MAX_SYMBOL_SIZE 32/*31 chars + '\0'*/
#define UNLIMITED 9999/*Will be used specifically when the amount of parameters for a certain operator is unlimited(db,dh,dw)*/
#define MAX_MEMORY 4096/*For code and data images*/
#define ONE_BYTE 1
#define TWO_BYTES 2
#define THREE_BYTES 3
#define FOUR_BYTES 4
#define BITS_PER_BYTE 8
#define MIN_ARGS 2

/*Instructions related*/
#define INSTRUCTIONS_NUM 27
#define MAX_INST_PARAMS 4
#define IC_INITIAL_ADDRESS 100

/*Opcodes*/
#define I_BRANCH_MIN_OPCODE 15
#define I_BRANCH_MAX_OPCODE 18
#define JMP_OPCODE 30
#define HLT_OPCODE 63
#define CALL_OPCODE 32

/*Directive related*/
#define DIRECTIVES_NUM 6

/*Registers*/
#define MAX_REGISTER 31
#define MIN_REGISTER 0

/*Parameters*/
#define FIRST_PARAMETER 0
#define SECOND_PARAMETER 1
#define THIRD_PARAMETER 2
#define TWO_PARAMETERS 2
#define THREE_PARAMETERS 3

/*Instruction Address*/
#define SHIFT_OPCODE 26
#define SHIFT_RS 21
#define SHIFT_RT 16
#define SHIFT_RD 11
#define SHIFT_FUNC 6
#define REG_LABEL_SHIFT 25

/*Masking*/
#define MASK_ONE_BYTE 0xFF
#define MASK_TWO_BYTES 0xFFFF

/*Shifting to match little endian*/
#define SHIFT_ONE_BYTE 8
#define SHIFT_TWO_BYTES 16
#define SHIFT_THREE_BYTES 24
#define OFFSET_SECOND_ADDRESS 1
#define OFFSET_THIRD_ADDRESS 2
#define OFFSET_FOURTH_ADDRESS 3

#endif


