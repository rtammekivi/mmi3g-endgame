#ifndef CLWTNAMETABLE_H
#define CLWTNAMETABLE_H

#pragma interface

class CLwtNameTable {
public:
    enum { SchemaCategory = 5000, SchemaStreet = 7000 };

    void setFormat(const char *format) __asm__("FUN_08cce074");
    void setSchema(int schema) __asm__("FUN_08f1e740");
    int convert(int country, int table, char *text) __asm__("FUN_08cce590");
};

#endif
