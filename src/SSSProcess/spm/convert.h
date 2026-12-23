#include "spm.h"

struct SPMText {
    const char *str;
};

struct SPMConverter {
    void *cdispatcher;
    void *spellm;
    int f8[8];
    void *lists;
    int f44[3];
    void *scl;
    int f60;
    char *convertColumn;
    int store;
    void *sml;
    int f76;
    int smlSize;
    int f84[2];
    int dbid;
    int f96[2];
    int stopOnError;
    int stopOnEntryError;
    struct SPMText *text;
};

int dynstring_reset(struct SPMText *text);
int dynstring_append(struct SPMText *text, const char *fmt, ...);
int StarRecSML_GetState(void *sml, int *state, int *line);
