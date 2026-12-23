/**
 * @file .h
 * @author James Ogle
 * @brief All-incompassing data type
 *
 * Value data structure was inspired by Dr. James Plank
 * from when I took is systems programming course at the
 * University of Tennessee. This data structure will
 * support other headers files in the `C-Library` and
 * but will still require separate helper functions for
 * to handle the actual data type of the values being 
 * inputted into the data structures. Important for
 * designing trees since the key value calculation
 * is dependent upon the underlying data-type of the
 * Value. Should note that you are making a handshake
 * with libraries using Value's that when you create
 * a 'object' storing Values, all underlying data-types
 * of the Values will be the same (eg. all ints, no 
 * mixing with doubles or strings, vice versa)
 * **/

#pragma once

#ifndef VALUE_H
#define VALUE_H

typedef union {
    int i;
    long l;
    float f;
    double d;
    void *v;
    char *str;
    char *nstr;
    char c;
    unsigned char uc;
    short sh;
    unsigned short ush;
    unsigned int ui;

} Value;

/**
 * None of these helper functions below will call malloc on the value
 * inputted into the function. This is especially important for any 
 * function expecting a pointer input since you will need to make sure
 * that point in memory will not be deleted later.
 **/
extern Value newValueInt(int i);
extern Value newValueDouble(double d);
extern Value newValueFloat(int f);
extern Value newValueChar(char c);
extern Value newValueStr(char* str);
extern Value newValueNstr(char* nstr);
extern Value newValueV(void* v);
extern Value newValueUc(unsigned char uc);
extern Value newValueSh(short sh);
extern Value newValueUsh(unsigned short ush);
extern Value newValueUi(unsigned int ui);

extern Value JNULL; // null Value
                   
extern int valueInt(Value);
extern float valueFloat(Value);
extern double valueDouble(Value);
extern char valueChar(Value);
extern char* valueStr(Value);
extern char* valueNstr(Value);
extern void* valueV(Value);
extern unsigned char valueUc(Value);
extern short valueSh(Value);
extern unsigned short valueUsh(Value);
extern unsigned int valueUi(Value);

#endif
