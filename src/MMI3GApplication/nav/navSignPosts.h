#ifndef NAVSIGNPOSTS_H
#define NAVSIGNPOSTS_H

struct SQuotient {
    int quot;
    int rem;
};

extern "C" {
void *memset(void *to, int value, unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
char *strncpy(char *to, const char *from, unsigned int size);
char *strchr(const char *text, int letter);
int strtol(const char *text, char **end, int base);
int strtoul(const char *text, char **end, int base);
int abs(int value);
SQuotient div(int value, int divisor);
}

#endif
