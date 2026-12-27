/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGArrayReaderC1EPKvj=0x08d2f8f0 _ZN21CGManeuverDescriptionC1Ev=0x08d2fb2c _ZN21CGManeuverDescriptionD1Ev=0x085742ec _ZN17CGManeuverElementC1E18EManeuverEventTypehh=0x0833f9b8 _ZN17CGManeuverElementD1Ev=0x0833fa22 _ZN14CGSignPostTextC1EiRK9CHBString=0x08340b54 sprintf=0x0804bf58 */
#include "CGArrayReader.h"
#include "CGManeuverDescription.h"
#include "CHBTrace.h"
#include "CMostProperty.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CHBTraceInfo descriptionTrace __asm__("d_09d0d1d0");
extern const CHBTraceInfo dataTrace __asm__("d_09d0d1dc");
extern const char s_length[] __asm__("s_098335d0");
extern const char s_numberOfManeuver[] __asm__("s_098335dc");
extern const char s_maneuverId[] __asm__("s_098335f4");
extern const char s_nextManeuverDescriptor[] __asm__("s_09833600");
extern const char s_signPostDescription[] __asm__("s_09833620");
extern const char s_text[] __asm__("s_0983363c");
extern const char s_distanceToDestination[] __asm__("s_09833640");
extern const char s_distance[] __asm__("s_09833658");
extern const char s_size[] __asm__("s_09833664");
extern const char s_byte[] __asm__("s_0983366c");

static inline int isText(char character) { return character != 0; }
static inline int isFree(unsigned used) { return used < 199; }

void CGManeuverDescriptions::read(const unsigned char *data, unsigned size)
{
    enum { NextManeuver = 1, SignPosts = 2, Distance = 3 };
    enum { Utf8 = 2, MaximumText = 200 };

    CHBTrace trace(&descriptionTrace);
    trace.info(s_length, size);
    clear();
    int hasData = data != 0;
    int hasSize = size != 0;
    if (hasData & hasSize) {
        CGArrayReader reader(data, size);
        unsigned count = reader.readUnsignedShort();
        trace.info(s_numberOfManeuver, count);
        char text[MaximumText];
        unsigned i;
        text[0] = i = 0;
        while (i < count) {
            unsigned id = reader.readUnsignedShort();
            trace.info(s_maneuverId, id);
            reader.readUnsigned();
            unsigned chunks = reader.readUnsignedShort();
            CGManeuverDescription description;
            description.m_id = id;
            append(description);
            for (unsigned chunk = 0; chunk < chunks; chunk++) {
                int type = reader.readUnsignedShort();
                unsigned length = reader.readUnsigned();
                switch (type) {
                case NextManeuver: {
                    trace.info(s_nextManeuverDescriptor);
                    unsigned elements = reader.readUnsignedShort();
                    for (unsigned short element = 0; element < elements; element++) {
                        last().m_elements.append(CGManeuverElement(EManeuverEventType(reader.readByte()), reader.readByte(),
                                                                   reader.readByte()));
                    }
                    break;
                }
                case SignPosts: {
                    trace.info(s_signPostDescription);
                    reader.readUnsigned();
                    unsigned texts = reader.readUnsigned();
                    last().m_signs.m_maneuver = id;
                    for (unsigned i = 0; i < texts; i++) {
                        int textType = reader.readUnsignedShort();
                        if (reader.readByte() == Utf8) {
                            unsigned used = 0;
                            char character = reader.readByte();
                            while (isText(character) & isFree(used)) {
                                text[used] = character;
                                used++;
                                character = reader.readByte();
                            }
                            text[used] = 0;
                            CHBString value(text);
                            CGSignPostText sign(textType, value);
                            last().m_signs.append(sign);
                        } else {
                            unsigned used = 0;
                            text[0] = 0;
                            char character = reader.readByte();
                            while (character != 0) {
                                if (used < MaximumText - 2) {
                                    if (character < 0) {
                                        text[used] = 0xc3;
                                        used++;
                                        text[used] = character - 0x40;
                                        used++;
                                    } else {
                                        text[used] = character;
                                        used++;
                                    }
                                    text[used] = 0;
                                }
                                character = reader.readByte();
                            }
                            CHBString value(text);
                            CGSignPostText sign(textType, value);
                            last().m_signs.append(sign);
                        }
                        if (trace.isEnabled(8))
                            trace.info(s_text, text);
                    }
                    break;
                }
                case Distance:
                    trace.info(s_distanceToDestination);
                    last().m_distance = reader.readUnsigned();
                    trace.info(s_distance, last().m_distance);
                    break;
                default:
                    reader.skip(length);
                    break;
                }
            }
            i++;
        }
    }
}

void CGManeuverDescriptions::read(const CMostPayload &payload)
{
    enum { BytesPerLine = 8, MaximumLine = 100 };

    CHBTrace trace(&dataTrace);
    if (trace.isEnabled(8)) {
        trace.info(s_size, payload.size());
        char buffer[MaximumLine];
        unsigned i = 0;
        buffer[0] = 0;
        int bytes = 0;
        unsigned count = payload.size();
        char *end = buffer;
        if (i < count) {
            for (; i < payload.size(); i++) {
                bytes++;
                end += sprintf(end, s_byte, payload.data()[i]);
                if (bytes == BytesPerLine) {
                    bytes = 0;
                    trace.info(s_text, buffer);
                    end = buffer;
                }
            }
        }
        if (bytes)
            trace.info(s_text, buffer);
    }
    read(payload.data(), payload.size());
}
