#ifndef DECIMAL_CONVERT_H
#define DECIMAL_CONVERT_H

/* 
Takes an unsigned char from 0-254 and returns a string of the decimal equivalent.
This version will display "7" as "7".
Keep in mind that the value returned is not persistent. It will be replaced in memory on another call of the function.
*/ 
//char* get_decimal_string_from_num_no_zeroes(unsigned char num);
/* 
Takes an unsigned char from 0-254 and returns a string of the decimal equivalent.
This version will display "7" as "__7" (spaces, not underlines).
Keep in mind that the value returned is not persistent. It will be replaced in memory on another call of the function.
*/ 
//char* get_decimal_string_from_num_no_zeroes_padded(unsigned char num);
/* 
Takes an unsigned char from 0-254 and returns a string of the decimal equivalent.
This version will display "7" as "007".
Keep in mind that the value returned is not persistent. It will be replaced in memory on another call of the function.
*/ 
char* get_decimal_string_from_num_with_zeroes(unsigned char num);
#endif