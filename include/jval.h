/**
 * @file jval.h
 * @author James Ogle
 * @brief All-incompassing data type
 *
 * Jval data structure was inspired by Dr. James Plank
 * from when I took is systems programming course at the
 * University of Tennessee. This data structure will
 * support other headers files in the `C-Library` and
 * but will still require separate helper functions for
 * to handle the actual data type of the values being 
 * inputted into the data structures. Important for
 * designing trees since the key value calculation
 * is dependent upon the underlying data-type of the
 * Jval. Should note that you are making a handshake
 * with libraries using Jval's that when you create
 * a 'object' storing Jvals, all underlying data-types
 * of the Jvals will be the same (eg. all ints, no 
 * mixing with doubles or strings, vice versa)
 * **/

#pragma once

#include <cstddef>
#ifndef JVAL_H
#define JVAL_H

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

} Jval;

/**
 * None of these helper functions below will call malloc on the value
 * inputted into the function. This is especially important for any 
 * function expecting a pointer input since you will need to make sure
 * that point in memory will not be deleted later.
 **/
extern Jval newJvalInt(int i);
extern Jval newJvalDouble(double d);
extern Jval newJvalFloat(int f);
extern Jval newJvalChar(int c);
extern Jval newJvalStr(char* str);
extern Jval newJvalNstr(char* nstr);
extern Jval newJvalV(void* v);
extern Jval newJvalUc(unsigned char uc);
extern Jval newJvalSh(unsigned short sh);
extern Jval newJvalUsh(unsigned short ush);
extern Jval newJvalUi(unsigned int ui);

extern Jval JNULL; // null Jval
                   
extern int jvalInt(Jval);
extern float jvalFloat(Jval);
extern double jvalDouble(Jval);
extern double jvalChar(Jval);
extern double jvalStr(Jval);
extern double jvalNstr(Jval);
extern double jvalV(Jval);
extern double jvalUc(Jval);
extern double jvalSh(Jval);
extern double jvalUsh(Jval);
extern double jvalUi(Jval);

#endif
