#ifndef T2K_H
#define T2K_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tsiMemObject tsiMemObject;
typedef struct InputStream InputStream;

typedef struct
{
    int t00;
    int t01;
    int t10;
    int t11;
} T2K_TRANS_MATRIX;

typedef struct
{
    int reserved[35];
    short preferedPlatformID;
    short preferedPlatformSpecificID;
} sfntClass;

typedef struct
{
    int reserved0[18];
    int enableSbits;
    int reserved1[8];
    int yAscender;
    int reserved2[24];
    int xAdvanceWidth16Dot16;
    int reserved3[3];
    int fTop26Dot6;
    int fLeft26Dot6;
    int reserved4[9];
    int width;
    int height;
    int rowBytes;
    unsigned char* baseAddr;
    unsigned char* baseARGB;
    int reserved5[24];
    sfntClass* font;
} T2K;

tsiMemObject* tsi_NewMemhandler(int* errCode);
void tsi_DeleteMemhandler(tsiMemObject* mem);
InputStream* New_InputStream3(tsiMemObject* mem, unsigned char* data, unsigned length, int* errCode);
void Delete_InputStream(InputStream* in, int* errCode);
int FF_FontTypeFromStream(InputStream* in, int* errCode);
sfntClass* FF_New_sfntClass(tsiMemObject* mem, int fontType, int fontNum, InputStream* in, void* nonRomMem,
    unsigned nonRomLength, int* errCode);
T2K* NewT2K(tsiMemObject* mem, sfntClass* font, int* errCode);
void T2K_NewTransformation(T2K* t, int doSetUpNow, int xRes, int yRes, T2K_TRANS_MATRIX* trans, int enableSbits,
    int* errCode);
unsigned T2K_GetGlyphIndex(T2K* t, unsigned short charCode, int* errCode);
void T2K_RenderGlyph(T2K* t, int charCode, signed char xFracDelta, signed char yFracDelta, unsigned char greyScale,
    unsigned short cmd, int* errCode);
void T2K_PurgeMemory(T2K* t, int level, int* errCode);

#ifdef __cplusplus
}
#endif

#endif
