#include "toggle_case.h"

char toggle_case(char c) {
    if (c <= 'z' && c >= 'a') return c - 32;
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}