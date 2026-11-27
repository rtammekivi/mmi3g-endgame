#ifndef GCF_H
#define GCF_H

#include <stddef.h>
#include "pal.h"

int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int StarRec_PAL_sscanf(const char *text, const char *format, ...);
void *internStarRec_PAL_realloc(void *ptr, unsigned int size);

enum {
    GCF_OK,
    GCF_ERR_PARAM,
    GCF_ERR_INTERNAL,
    GCF_ERR_SYNTAX,
    GCF_ERR_EOF,
    GCF_ERR_MEMORY,
    GCF_ERR_HANDLE,
    GCF_ERR_NOHEADER
};

enum {
    GCF_NONE,
    GCF_IDENTIFIER,
    GCF_STRING,
    GCF_INT,
    GCF_HASHINT,
    GCF_LIST,
    GCF_SEQUENCE
};

typedef struct GCFAddr {
    char *name;
    struct GCFAddr *sub;
} GCFAddr;

typedef struct GCFFV GCFFV;

typedef struct GCFTypeDef {
    int type;
    int count;
    GCFFV *sequence;
    struct GCFTypeDef *of;
} GCFTypeDef;

typedef union {
    char *text;
    int number;
    GCFFV *list;
} GCFValue;

struct GCFFV {
    GCFFV *next;
    char *name;
    int attribType;
    GCFValue attrib;
    int valueType;
    GCFValue value;
    GCFTypeDef *typeDef;
};

enum {
    GCF_TOKEN_IDENTIFIER,
    GCF_TOKEN_NUMBER,
    GCF_TOKEN_STRING,
    GCF_TOKEN_COMMENT,
    GCF_TOKEN_TEXT,
    GCF_TOKEN_LBRACE,
    GCF_TOKEN_RBRACE,
    GCF_TOKEN_LBRACKET,
    GCF_TOKEN_RBRACKET,
    GCF_TOKEN_LPAREN,
    GCF_TOKEN_RPAREN,
    GCF_TOKEN_EQUALS,
    GCF_TOKEN_LESS,
    GCF_TOKEN_GREATER,
    GCF_TOKEN_PLUS,
    GCF_TOKEN_MINUS,
    GCF_TOKEN_STAR,
    GCF_TOKEN_SEMICOLON,
    GCF_TOKEN_COMMA,
    GCF_TOKEN_SLASH,
    GCF_TOKEN_BAR,
    GCF_TOKEN_HASH,
    GCF_TOKEN_COLON,
    GCF_TOKEN_DOT,
    GCF_TOKEN_OK,
    GCF_TOKEN_PARAM,
    GCF_TOKEN_EOF,
    GCF_TOKEN_OPENSTRING,
    GCF_TOKEN_BADESCAPE,
    GCF_TOKEN_UNUSED,
    GCF_TOKEN_UNKNOWN,
    GCF_TOKEN_CONTROL,
    GCF_TOKEN_OPENCOMMENT
};

typedef struct {
    unsigned char *text;
    unsigned int pos;
    int pushback;
    int type;
    unsigned char *token;
    int tokenLength;
    int number;
} GCFLexer;

int GCFLexer_Init(GCFLexer *lx);
int GCFLexer_PushBack(GCFLexer *lx);
int GCFLexer_SetText(GCFLexer *lx, unsigned char *text);
int GCFLexer_NextToken(GCFLexer *lx);

typedef enum {
    GCF_ERROR_NONE
} GCFError;

typedef struct {
    GCFError error;
    int depth;
    GCFLexer lexer;
} GCFContext;

typedef enum {
    GCF_NONE_TYPE
} GCFType;

typedef struct {
    GCFType type;
    int ctrl;
    int id;
    GCFAddr *dest;
    GCFAddr *src;
    void *name;
    GCFFV *params;
} GCFStruct;

typedef struct {
    GCFStruct gcf;
    GCFContext *context;
    unsigned int magic;
} GCFMessage;

typedef struct GCFListNode {
    struct GCFListNode *next;
    void *data;
} GCFListNode;

typedef struct {
    GCFListNode *head;
    GCFListNode *current;
    GCFListNode *tail;
} GCFList;

int GCFList_Init(GCFList **list);
int GCFList_DeInit(GCFList **list);
int GCFList_Prepend(GCFList *list, void *data);
int GCFList_First(GCFList *list, void **data);
int GCFList_Next(GCFList *list, void **data);
int GCFList_Remove(GCFList *list, void *data);

typedef struct {
    char *data;
    int length;
    int size;
    int reserved;
} GCFString;

int GCFString_Create(GCFString **str);
int GCFString_Destroy(GCFString **str);
int GCFString_Appendf(GCFString *str, const char *format, ...);
int GCFString_Copy(GCFString *str, char *dst);
int GCFString_Length(GCFString *str);
int GCFString_AppendQuoted(const unsigned char *text, GCFString *str);

#define GCF_MAGIC_MASK 0x0fffff00
#define GCF_MAGIC 0x0cde7400
#define GCF_MAGIC_CREATED 0x0cde7411
#define GCF_MAGIC_HEADER 0x0cde7444
#define GCF_MAGIC_PARAMS 0x0cde7488

typedef struct {
    GCFList *list;
    StarRec_PAL_Mutex mutex;
    unsigned int magic;
} GCFParser;

int GCFStruct_FreeGCFAddr(GCFAddr *addr);
int GCFStruct_FreeTypeDefinition(GCFTypeDef *def);
int GCFStruct_FreeFV(GCFFV *fv);
int GCFStruct_FreeGCFStruct(GCFStruct *gcf);
int GCFStruct_Init(void **gcf);
int GCFStruct_AddGCFSubAddr(GCFAddr **addr, GCFAddr *from);
int GCFStruct_AddGCFAddr(GCFAddr **addr, const char *name);
int GCFStruct_InitFV(GCFFV **fv, const char *name);
int GCFStruct_AppendFV(GCFStruct *gcf, GCFFV *fv);
int GCFStruct_AppendListFV(GCFFV *list, GCFFV *fv);
int GCFStruct_SetFV_Value(GCFFV *fv, int type, ...);
int GCFStruct_SetFV_Attrib(GCFFV *fv, int type, ...);

int GCFParse_ParseHeader(GCFParser *parser, unsigned char *text, GCFMessage **result);
int GCFParse_ParseParameter(GCFParser *parser, unsigned char *text, GCFMessage *msg);

#endif
