#ifndef DA_VCEXPORT_H
#define DA_VCEXPORT_H

struct DA_vcParser;

struct DA_Instance {
    void *owner;
    char pad004[0x90 - 0x04];
    void *sysCallMgr;
    char pad094[0x98 - 0x94];
    void *sysCallHdr;
    char pad09c[0x12c - 0x9c];
    int sysCallId;
    int sysCall;
    char pad134[0x154 - 0x134];
    struct DA_vcParser *parser;
};

struct DA_vcProp {
    char pad0[0x10];
    int last;
    void *params;
    void *values;
};

struct DA_vcParser {
    char pad0[0x1806];
    char buf[0x40e4 - 0x1806];
    char param[100];
    int version;
    int charset;
    int encoding;
    int result;
    char pad4158[0x415c - 0x4158];
    int foldState;
    int request;
    char pad4164[0x4214 - 0x4164];
    int pending;
};

int GCFStrArray_GetNumOfItems(void *a, int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, int i, char **s) __asm__("FUN_08047334");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int DA_vcExport_Encode_strcat(struct DA_Instance *self, char *dst, int max, const char *src, int charset, int encoding)
    __asm__("FUN_080be534");
int DA_vcExport_Encode_strcatFold(char *dst, const char *src) __asm__("FUN_080be48c");
int DA_vcExport_Extract_PropParam(struct DA_Instance *self, void *pParamList, char *dst, int version, int charset,
                                  int encoding) __asm__("FUN_080be5d8");

extern const char da_vcColon[] __asm__("s_082de67c");
extern const char da_vcCrlf[] __asm__("s_082de458");

#endif
