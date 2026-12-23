/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc strncpy=0x0804b1ac */
#include "cdmTools.h"
#include "cdmDriver.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

extern const CNavTraceChannel cdmWarning __asm__("d_09a5bbf4");

extern const char cdmToolsCopyNameFailedText[] __asm__("s_0987dabc");
extern const char cdmToolsCopyNameFailedText2[] __asm__("s_0987db4c");
extern const char cdmToolsCopyNameFailedText3[] __asm__("s_0987dbdc");
extern const char cdmGetStringWithoutExtensionText[] __asm__("s_0987dc10");
extern const char cdmCopyFileNameWithText[] __asm__("s_0987dca8");

int copyCdmName(char *name, int size, const char *source, int length)
{
    if (CDM_UNLIKELY(!name || !size)) {
        CDM_TRACE(cdmFileFatal, cdmToolsCopyNameFailedText, CDM_INVALID_HANDLE, 53);
        return CDM_INVALID_HANDLE;
    }
    if (!source) {
        CDM_TRACE(cdmFileFatal, cdmToolsCopyNameFailedText2, CDM_INVALID_HANDLE, 58);
        return CDM_INVALID_HANDLE;
    }
    for (;;) {
        if (!size) {
            *--name = 0;
            CDM_TRACE(cdmWarning, cdmToolsCopyNameFailedText3, name);
            return -106;
        }
        if (!length) {
            *name = 0;
            return CDM_OK;
        }
        *name = *source;
        if (!*source)
            return CDM_OK;
        name++;
        source++;
        size--;
        length--;
    }
}

int cutExtension(char *text)
{
    if (!text) {
        CDM_TRACE(cdmFileFatal, cdmGetStringWithoutExtensionText, CDM_INVALID_HANDLE, 98);
        return CDM_INVALID_HANDLE;
    }
    while (*text) {
        if (*text != '.')
            text++;
        else
            *text = 0;
    }
    return CDM_OK;
}

int copyCdmText(char *text, const char *source, int size, int length)
{
    int dot = -1;
    int count = 0;
    const char *current = source;
    if (CDM_UNLIKELY(!text || !source) || CDM_UNLIKELY(!source || !size) || !length) {
        CDM_TRACE(cdmError, cdmCopyFileNameWithText);
        return CDM_INVALID_HANDLE;
    }
    memset(text, 0, size);
    for (;;) {
        if (CDM_UNLIKELY(*current == ';' || !*current))
            break;
        if (length == count)
            break;
        if (*current == '.')
            dot = count;
        current++;
        count++;
    }
    if ((unsigned int)count < size) {
        strncpy(text, source, count);
        return CDM_OK;
    }
    if (dot == -1) {
        strncpy(text, source, size);
        text[size - 1] = 0;
    } else {
        int extension = count - dot;
        int base = size - extension - 1;
        if (extension > 6) {
            extension = 7;
            base = size - 8;
        }
        strncpy(text, source, base);
        strncpy(text + base, source + dot, extension);
        text[size - 1] = 0;
    }
    return CDM_OK;
}
