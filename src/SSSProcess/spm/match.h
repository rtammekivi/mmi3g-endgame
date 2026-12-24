#include "spm.h"

struct SPMNameNode {
    const char *name;
    struct SPMNameNode *next;
};

struct SPMMultiListConfig {
    char *name;
    struct SPMNameNode *first;
    int temporary;
    struct SPMMultiListConfig *next;
};

struct SPMMultiList {
    char *name;
    int count;
    struct SpellmTLM *twoListMatch;
    void *spellm;
    void *f16;
    char **names;
    int *pairs;
};

struct SPMMatcher {
    void *cdispatcher;
    void *handle;
    int state;
    int error;
    int f16[3];
    int abort;
    int f32[4];
    void *confMatrix;
    int f52;
    void *uniConv;
    int f60;
    void *wide;
    unsigned wideSize;
    void *lists;
    void *result;
    struct SPMMultiListConfig *config;
    struct SPMMultiList *multiList;
    int tracing;
    void *tracer;
    void *traceMutex;
    unsigned *info;
    void *compare;
    int failed;
    int f112[2];
    char **text;
};

int SPMMatchSCLDeleteOneSCL(struct SPMMatcher *matcher, const char *name, int temporary) __asm__("FUN_080809a8");
