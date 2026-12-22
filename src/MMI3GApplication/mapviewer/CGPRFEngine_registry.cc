/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP8CGPRFontEixEi=0x08cfd854 _ZN7CHBListIPKhEixEi=0x08cfd984 _ZN7CHBListIP8CGPRFontE6insertEiiPKS1_=0x08cfdb58 _ZN7CHBListIPKhE6insertEiiPKS1_=0x08cfda08 _ZN8CGPRFontC1EPKhS1_PKchiii=0x08cff164 _Znwj=0x0807e738 strcmp=0x0804bcd4 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"
#include "CHBList.h"
#include "CHBTrace.h"

extern "C" int strcmp(const char *, const char *) __attribute__((pure));

void *operator new(unsigned size) throw();

struct pthread_mutex_t;
extern "C" int pthread_mutex_lock(pthread_mutex_t *mutex);
extern "C" int pthread_mutex_unlock(pthread_mutex_t *mutex);

extern const CHBTraceInfo registerFontTrace __asm__("FUN_09d0b76c");
extern template class CHBList<const UInt8 *>;
extern template class CHBList<CGPRFont *>;

extern pthread_mutex_t fontMutex __asm__("FUN_09d0b728");
extern CHBList<const UInt8 *> fontFiles __asm__("FUN_09d0b730");
extern CHBList<CGPRFont *> fonts __asm__("FUN_09d0b740");
extern UInt8 fontFileAmount __asm__("FUN_09a5ae98");
extern UInt16 fontAmount __asm__("FUN_09a5ae9a");

const CGPRFont *findFont(const char *name, int size, int style, int weight) __asm__("FUN_08cfd888");

const CGPRFont *findFont(const char *name, int size, int style, int weight)
{
    pthread_mutex_lock(&fontMutex);
    const CGPRFont *best = fontAmount ? fonts[0] : 0;
    int bestDifference = 1000;
    for (int i = 0; i < fontAmount; i++) {
        const CGPRFont *font = fonts[i];
        if (font->weight() == weight && font->style() == style && name && font->name() && strcmp(name, font->name()) == 0) {
            if (font->size() == size) {
                best = font;
                break;
            }
            int difference = font->size() - size;
            if (difference < 0 ? -difference < bestDifference : difference < bestDifference) {
                bestDifference = difference;
                if (difference < 0)
                    bestDifference = -difference;
                best = font;
            }
        }
    }
    pthread_mutex_unlock(&fontMutex);
    return best;
}

enum { MaxFontAmount = 50 };

inline int readShort(const UInt8 *data)
{
    return (data[0] << 8) | data[1];
}

inline UInt16 readFlags(const UInt8 *data)
{
    return (data[0] << 8) | data[1];
}

inline int readLong(const UInt8 *data)
{
    return (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
}

void registerFonts(const UInt8 *file) __asm__("FUN_08cfdc58");

void registerFonts(const UInt8 *file)
{
    CHBTrace trace(&registerFontTrace);
    if (file) {
        pthread_mutex_lock(&fontMutex);
        int i = fontFileAmount;
        while (--i >= 0 && file != fontFiles[i])
            ;
        if (i < 0) {
            fontFiles.insert(fontFiles.count(), 1, &file);
            fontFileAmount++;
            const UInt8 *data = file;
            int version = readLong(data + 4);
            const char *name = reinterpret_cast<const char *>(data + 12);
            data += 44;
            unsigned flags = readFlags(data);
            data++;
            data += 2;
            int bitsPerPixel = *data++;
            int amount = readShort(data);
            data += 4;
            int codes = readLong(data);
            data += 4;
            for (amount--; amount >= 0; amount--) {
                int offset = readLong(data);
                data += 4;
                if (fontAmount < MaxFontAmount) {
                    CGPRFont *font = new CGPRFont(file + offset, file + codes, name, bitsPerPixel, flags & 1, (flags >> 1) & 1, version);
                    fonts.insert(fonts.count(), 1, &font);
                    fonts[fontAmount]->setId(fontAmount);
                    fontAmount++;
                }
            }
        }
        pthread_mutex_unlock(&fontMutex);
    }
}
