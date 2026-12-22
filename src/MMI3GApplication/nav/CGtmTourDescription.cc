/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CLocationTextC1EPKc=0x08e9d280 memcpy=0x08049910 */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

extern const char s_descriptionsMissing[] __asm__("s_09425288");

class CLocationText {
public:
    CLocationText(const char *text) __asm__("FUN_08e9d280");

private:
    int m_values[66];
};

class CLocationDescription {
public:
    void clear() __asm__("FUN_0821233c");
};

int appendText(CLocationDescription *description, const int &type, const CLocationText &text) __asm__("FUN_08ea10fc");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CGtmTourDescription {
public:
    int readDescription(unsigned int position, CLocationDescription *description, unsigned int size)
        __asm__("FUN_082322a8");

private:
    int m_values[10];
    CGtmFileReader *m_reader;
};

int CGtmTourDescription::readDescription(unsigned int position, CLocationDescription *description, unsigned int size)
{
    int isRead = 0;
    if (areBoth(description != 0, size <= 1023)) {
        description->clear();
        if (m_reader) {
            const char *data = (const char *)m_reader->read(position, size);
            if (data) {
                unsigned int length = isRead;
                unsigned int count;
                memcpy(&count, data, sizeof(count));
                const char *entry = data + 4;
                isRead = 1;
                for (unsigned int i = 0; i < count; i++) {
                    int type;
                    memcpy(&type, entry, sizeof(type));
                    entry += 4;
                    memcpy(&length, entry, sizeof(length));
                    if (length < 1024 - (entry - data)) {
                        entry += 4;
                        char text[256];
                        memcpy(text, entry, length > 256 ? 256 : length);
                        if (entry + length < data + size) {
                            while (entry[length] && length <= 254) {
                                text[length] = entry[length];
                                length++;
                            }
                        }
                        text[length > 255 ? 255 : length] = 0;
                        entry += length + 1;
                        appendText(description, type, CLocationText(text));
                    } else {
                        navTrace(gtmFileTrace, s_descriptionsMissing, position, size, count);
                        break;
                    }
                }
            }
        }
    }
    return isRead;
}
