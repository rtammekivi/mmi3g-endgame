#ifndef CDMTOOLS_H
#define CDMTOOLS_H

int copyCdmText(char *text, const char *source, int size, int length) __asm__("FUN_08e9a324");
int copyCdmName(char *name, int size, const char *source, int length) __asm__("FUN_08e9a244");
unsigned int readBothEndian16(const void *data) __asm__("FUN_08e9a428");
int readBothEndian32(const void *data) __asm__("FUN_08e9a446");

#endif
