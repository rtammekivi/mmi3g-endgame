#ifndef TOOL_DBC_H
#define TOOL_DBC_H

void tool_dbc_terminate(int pid) __asm__("FUN_0805f980");
int tool_dbc_instantiate_file(const char *name) __asm__("FUN_0805f9c0");

#endif
