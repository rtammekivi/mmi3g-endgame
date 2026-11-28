#ifndef CFLASHIT_H
#define CFLASHIT_H

class CFlashIt
{
public:
    CFlashIt();
    ~CFlashIt();

    char *findOptsAndArgsInString(char *string, char option, int *length);
    int pickOptsAndFlash(char *string);

private:
    char mArgument[125];
};

#endif
