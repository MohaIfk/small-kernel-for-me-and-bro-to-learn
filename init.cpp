/* init.cpp */
#include <stdint.h>

extern "C" {
// Defined in linker.ld
extern void (*_init_array_start[])(void);
extern void (*_init_array_end[])(void);

void call_global_constructors() {
  for (void (**func)(void) = _init_array_start; func < _init_array_end;
       func++) {
    (*func)();
  }
}
}
