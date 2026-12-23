#include "value.h"

Value newValueInt(int i) {
    Value jv;
    jv.i = i;
    return jv;
}

Value newValueDouble(double d) {
    Value jv;
    jv.d = d;
    return jv;
}

Value newValueFloat(int f) {
    Value jv;
    jv.f = f;
    return jv;
}

Value newValueChar(char c) {
    Value jv;
    jv.c = c;
    return jv;
}

Value newValueStr(char *str) {
    Value jv;
    jv.str = str;
    return jv;
}

Value newValueNstr(char *nstr) {
    Value jv;
    jv.nstr = nstr;
    return jv;
}

Value newValueV(void *v) {
    Value jv;
    jv.v = v;
    return jv;
}

Value newValueUc(unsigned char uc) {
    Value jv;
    jv.uc = uc;
    return jv;
}

Value newValueSh(short sh) {
    Value jv;
    jv.sh = sh;
    return jv;
}

Value newValueUsh(unsigned short ush) {
    Value jv;
    jv.ush = ush;
    return jv;
}

Value newValueUi(unsigned int ui) {
    Value jv;
    jv.ui = ui;
    return jv;
}

int valueInt(Value jv) { return jv.i; }
float valueFloat(Value jv) { return jv.f; }
double valueDouble(Value jv) { return jv.d; }
char valueChar(Value jv) { return jv.c; }
char* valueStr(Value jv) { return jv.str; }
char* valueNstr(Value jv) { return jv.nstr; }
void* valueV(Value jv) { return jv.v; }
unsigned char valueUc(Value jv) { return jv.uc; }
short valueSh(Value jv) { return jv.sh; }
unsigned short valueUsh(Value jv) { return jv.ush; }
unsigned int ValueUi(Value jv) { return jv.ui; }
