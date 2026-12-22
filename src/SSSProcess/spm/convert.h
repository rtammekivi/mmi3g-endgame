#include "spm.h"

struct SPMText {
    const char *str;
};

struct SPMConverter {
    void *cdispatcher;
    void *spellm;
    int f8[12];
    void *scl;
    int f60[3];
    void *sml;
    int f76[7];
    int stopOnError;
    int stopOnEntryError;
    struct SPMText *text;
};

int dynstring_reset(struct SPMText *text);
int dynstring_append(struct SPMText *text, const char *fmt, ...);
int StarRecSML_GetState(void *sml, int *state, int *line);
