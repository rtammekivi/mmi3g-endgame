#include "spm.h"

struct SPMNameNode {
    const char *name;
    struct SPMNameNode *next;
};

struct SPMNames {
    int f0;
    struct SPMNameNode *first;
};

struct SPMMultiListConfig {
    int f0[2];
    int temporary;
};

struct SPMMultiList {
    char *name;
    int count;
    void *twoListMatch;
    void *spellm;
    void *f16;
    char **names;
};

struct SPMMatcher {
    void *cdispatcher;
    void *handle;
    int state;
    int error;
    int f16[3];
    int abort;
    int f32[4];
    int f48;
    int f52[5];
    void *lists;
    void *result;
    struct SPMMultiListConfig *config;
    struct SPMMultiList *multiList;
    int f88[4];
    void *compare;
    int failed;
};

int SPMMatchSCLDeleteOneSCL(struct SPMMatcher *matcher, const char *name, int temporary) __asm__("FUN_080809a8");
