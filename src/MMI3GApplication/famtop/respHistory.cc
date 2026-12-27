/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 memset=0x0804b7cc strcpy=0x08048cd0 */
#include "CGapListener.h"

typedef __SIZE_TYPE__ size_t;

void *operator new[](size_t size) throw();

extern "C" {
void *memset(void *to, int value, size_t size);
char *strcpy(char *to, const char *from);
unsigned StarRec_PAL_strlen(const char *text) __asm__("FUN_08048f00");
int GCFStruct_GetListLength(GCFFV *list, int *length) __asm__("FUN_0804d27c");
}

int parseHexByte(unsigned char *value, const char *text) __asm__("FUN_09229704");

extern const char sData[] __asm__("s_099e86fc");

enum { FieldsPerEntry = 3 };

int respHistory(CGapListener *listener, int rc, void *cookie, GCFStruct *gcf)
{
    GCFFV *list = 0;
    int count = 0;
    SGapEntry *entries = 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sData, &list))
        rc = 1;
    else if (GCFStruct_GetListLength(list, &count))
        rc = 1;
    if (count % FieldsPerEntry == 0 && count >= FieldsPerEntry) {
        count /= FieldsPerEntry;
        entries = new SGapEntry[count];
        if (!entries)
            rc = 1;
        else {
            memset(entries, 0, count * sizeof(SGapEntry));
            int i = 0;
            for (GCFFV *fv = (GCFFV *)list->value; fv; fv = fv->next, i++) {
                SGapEntry *entry = &entries[i];
                char *name = new char[StarRec_PAL_strlen(fv->value) + 1];
                strcpy(name, fv->value);
                entry->m_name = name;
                fv = fv->next;
                if (!parseHexByte(&entry->m_type, fv->value)) {
                    rc = 1;
                    break;
                }
                fv = fv->next;
                if (!parseHexByte(&entry->m_value, fv->value)) {
                    rc = 1;
                    break;
                }
            }
        }
    } else
        rc = 1;
    int replyCount;
    const SGapEntry *reply;
    if (!rc) {
        replyCount = count;
        reply = entries;
    } else {
        replyCount = 0;
        reply = 0;
    }
    int result = listener->respHistory(rc, reply, replyCount, cookie);
    if (entries) {
        for (int i = 0; i < count; i++) {
            if (entries[i].m_name)
                delete entries[i].m_name;
        }
        delete[] entries;
    }
    return result;
}
