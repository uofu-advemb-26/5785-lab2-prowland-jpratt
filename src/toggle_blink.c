#include "toggle_blink.h"
  
bool toggle_blink(int count) {
    return count % 11 != 0;
}