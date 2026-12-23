#include "jval.h"

Jval newJvalInt(int i) {
    (void) i;
    return JNULL;
}

Jval newJvalDouble(double d) {
    (void) d;
    return JNULL;
}

Jval newJvalFloat(int f) {
    (void) f;
    return JNULL;
}

Jval newJvalChar(char c) {
    (void) c;
    return JNULL;
}

Jval newJvalStr(char *str) {
    (void) str;
    return JNULL;
}

Jval newJvalNstr(char *nstr) {
    (void) nstr;
    return JNULL;
}

Jval newJvalV(void *v) {
    (void) v;
    return JNULL;
}

Jval newJvalUc(unsigned char uc) {
    (void) uc;
    return JNULL;
}

Jval newJvalSh(short sh) {
    (void) sh;
    return JNULL;
}

Jval newJvalUsh(unsigned short ush) {
    (void) ush;
    return JNULL;
}

Jval newJvalUi(unsigned int ui) {
    (void) ui;
    return JNULL;
}

int jvalInt(Jval jv) { return jv.i; }
float jvalFloat(Jval jv) { return jv.f; }
double jvalDouble(Jval jv) { return jv.d; }
char jvalChar(Jval jv) { return jv.c; }
char* jvalStr(Jval jv) { return jv.str; }
char* jvalNstr(Jval jv) { return jv.nstr; }
void* jvalV(Jval jv) { return jv.v; }
unsigned char jvalUc(Jval jv) { return jv.uc; }
short jvalSh(Jval jv) { return jv.sh; }
unsigned short jvalUsh(Jval jv) { return jv.ush; }
unsigned int JvalUi(Jval jv) { return jv.ui; }
