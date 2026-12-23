/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN17SotAcdChunkHeaderC1EPKc=0x08f3e870 _ZN10SotAcdSignC1Ev=0x08f43ab4 _ZN17SotAcdChunkReaderC1EPKciiiiP10SotAcdSign=0x08f43d90 */
#include "SotNavigation.h"
#include "CNavTreeReader.h"

class SotAcdChunkHeader {
public:
    SotAcdChunkHeader(const char *data);
    ~SotAcdChunkHeader() {}
    int bounds(int *x, int *y, int *width, int *height) const __asm__("FUN_08f3e888");

private:
    const char *m_data;
};

class SotAcdChunkReader : public CNavTreeReader {
public:
    SotAcdChunkReader(const char *data, int x, int y, int width, int height, SotAcdSign *sign);
};

extern const char s_chunk[] __asm__("s_09925d64");

void movePosition(SotAcdPosition *position, int x, int y) __asm__("FUN_0827c5a4");

int AcdTrip::insertChunk(const SotAcdChunkData *data)
{
    SotAcdPosition high;
    SotAcdPosition low;
    SotAcdPosition place;
    int count = 0;
    int inserted = 0;
    unsigned int distance = m_list.listDistance();
    int result = 0;
    if (m_list.position(&place) && data) {
        SotAcdChunkHeader header(data->m_data);
        int height;
        int width;
        if (header.bounds(&low.m_x, &low.m_y, &width, &height)) {
            high.m_x = low.m_x + width;
            high.m_y = low.m_y + height;
            normalisePosition(&high);
            normalisePosition(&low);
            if (!distance || distance > data->m_distance) {
                SotAcdPosition upper;
                SotAcdPosition lower;
                result = 1;
                if (distance) {
                    normalisePosition(&place);
                    upper = place;
                    movePosition(&upper, distance, distance);
                    lower = place;
                    movePosition(&lower, -distance, -distance);
                } else {
                    upper = high;
                    lower = low;
                }
                SotAcdSign sign;
                SotAcdChunkReader reader(data->m_data, lower.m_x, lower.m_y, upper.m_x - lower.m_x, upper.m_y - lower.m_y, &sign);
                if (m_config.file(data->m_file)) {
                    while (reader.find()) {
                        int isAdded = m_list.add(sign.position(), sign.text(), data->m_file, sign.heading(), sign.info());
                        count++;
                        if (isAdded)
                            inserted++;
                    }
                }
                sotTrace(&sotDebug, s_chunk, data->m_number, data->m_distance, count, inserted);
            }
        }
    }
    return result;
}
