#include "spm.h"

struct SPMText {
    const char *str;
};

struct SPMConverter {
    void *cdispatcher;
    void *spellm;
    int state;
    int error;
    void *doneSema;
    void *abortSema;
    void *abortMutex;
    int abort;
    void *thread;
    void *queue;
    void *lists;
    int f44[3];
    void *scl;
    int f60;
    char *convertColumn;
    int store;
    void *sml;
    void *io;
    int smlSize;
    int p2p;
    int hasDbid;
    int dbid;
    int compression;
    int f100;
    int stopOnError;
    int stopOnEntryError;
    struct SPMText *text;
};

int dynstring_reset(struct SPMText *text);
int dynstring_append(struct SPMText *text, const char *fmt, ...);
int StarRecSML_GetState(void *sml, int *state, int *line);
