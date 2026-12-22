#ifndef VERSIONS_H
#define VERSIONS_H

#define VERSION_TYPE_NUMBER 15

typedef struct {
    unsigned char type;
    unsigned char major;
    unsigned char minor;
    unsigned char change;
    unsigned char year;
    unsigned char month;
    unsigned char day;
    int status;
    const char *text;
} fpga_version_t;

extern const fpga_version_t versions[];

#endif
