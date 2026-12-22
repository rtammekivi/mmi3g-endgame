/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBMemoryBufferC1Ev=0x0807dd08 _ZN15CHBMemoryBufferD1Ev=0x0807d524 */

#include "CHBTrace.h"
#include "CHBMemoryBuffer.h"
#include "vCardText.h"

extern const CHBTraceInfo traceDecodeNaviLocation __asm__("d_09d00258");
extern const char convertedText[] __asm__("s_09691940");
extern const char tooShortText[] __asm__("s_0969197c");
extern const char crcMismatchText[] __asm__("s_096919a8");
extern const CHBTraceInfo traceEncodeNaviLocation __asm__("d_09d0024c");
extern const char naviLocationText[] __asm__("s_096919d4");
extern const char naviLocationSizeText[] __asm__("s_096919e4");
extern const char crcText[] __asm__("s_096919fc");
extern const char crcSizeText[] __asm__("s_09691a08");
extern const char totalSizeText[] __asm__("s_09691a18");
extern const char base64Text[] __asm__("s_09691a34");

void decodeBase64(const char *text, CHBMemoryBuffer &stream) __asm__("FUN_088a94d4");
void encodeBase64(CHBMemoryBuffer &stream, CHBString &text, unsigned lineLength) __asm__("FUN_088a9318");
long long checksum(const char *data, int size, long long seed) __asm__("FUN_08883dd0");
int toString(const CHBMemoryBuffer &stream, CHBString &text) __asm__("FUN_0807d6fc");
CHBInputStream &operator>>(CHBInputStream &stream, long long &value) __asm__("FUN_0810f3d8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const long long &value) __asm__("FUN_0810f3f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");

enum {
    CHECKSUM_SIZE = 8,
    CHECKSUM_SEED = 27,
    LINE_LENGTH = 72
};

#define TRACE_ERROR(...)              \
    do {                              \
        trace.error(__VA_ARGS__);     \
    } while (0)

int decodeNaviLocation(const CHBString &text, CNaviContainer &container)
{
    CHBTrace trace(&traceDecodeNaviLocation);
    CHBMemoryBuffer stream;
    decodeBase64(text.c_str(), stream);
    if (trace.isEnabled(64))
        trace.debug(convertedText, text.length(), stream.size());
    if (stream.size() < CHECKSUM_SIZE) {
        TRACE_ERROR(tooShortText);
        return 0;
    }
    long long expected;
    stream >> expected;
    long long actual = checksum(stream.data() + CHECKSUM_SIZE, stream.size() - CHECKSUM_SIZE, CHECKSUM_SEED);
    if (expected != actual) {
        TRACE_ERROR(crcMismatchText, actual, expected);
        return 0;
    }
    stream >> container;
    return 1;
}

void encodeNaviLocation(const CNaviContainer &container, CHBString &text)
{
    CHBTrace trace(&traceEncodeNaviLocation);
    CHBMemoryBuffer location;
    location << container;
    CHBString dump;
    toString(location, dump);
    if (trace.isEnabled(64))
        trace.debug(naviLocationText, dump.c_str());
    if (trace.isEnabled(64))
        trace.debug(naviLocationSizeText, location.size());
    long long crc = checksum(location.data(), location.size(), CHECKSUM_SEED);
    trace.info(crcText, crc);
    CHBMemoryBuffer stream;
    stream << crc;
    if (trace.isEnabled(64))
        trace.debug(crcSizeText, stream.size());
    while (location.available()) {
        unsigned char character;
        location.get(character);
        stream << character;
    }
    if (trace.isEnabled(64))
        trace.debug(totalSizeText, stream.size());
    encodeBase64(stream, text, LINE_LENGTH);
    if (trace.isEnabled(64))
        trace.debug(base64Text, text.length(), text.c_str());
}
