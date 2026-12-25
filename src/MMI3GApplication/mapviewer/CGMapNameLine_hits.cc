/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameHit.h"
#include "CHBTrace.h"
#include "CGMapNameLine.h"

extern const CHBTraceInfo traceLineHit __asm__("d_09d85c14");
extern const char textLineName[] __asm__("s_09a00134");
extern const char noText[] __asm__("d_09a00300");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");

int CGMapNameLine::collectHits(const SGMapNamePoint &point, int radius, CGMapObjectSelection *hits)
{
    CHBTrace trace(&traceLineHit);
    if (trace.isEnabled(8))
        trace.info(textLineName, lineNameText(m_text->name()));
    int isHit = 0;
    if (m_style) {
        SGMapNameLineElement *element = m_elements;
        unsigned short index = 0;
        while (((element != 0) & !isHit) != 0) {
            if (element->m_letters) {
                while (((m_text->m_length > index) & !isHit) != 0) {
                    const SGMapNameLetter &letter = element->m_letters[index];
                    SGMapNamePoint position(&letter.m_position);
                    if (m_style->m_fonts->isRotated() && m_mode != 1) {
                        position.m_x += letter.m_offset.m_x;
                        position.m_y += letter.m_offset.m_y;
                    }
                    isHit = isNearRect(position.m_x, position.m_y, position.m_x + letter.m_width - 1, position.m_y + letter.m_height - 1, point, radius);
                    index++;
                }
            }
            if (isHit) {
                CGMapNameHit hit(noText);
                hit.m_type = 1;
                hit.m_name = CHBString(m_text->name());
                hit.m_element = element->m_element;
                hit.m_tile = (unsigned)element->m_tile;
                hit.m_id = 0;
                hit.m_distance = distance(element, point);
                hits->add(hit);
            }
            element = element->m_next;
        }
    }
    return isHit;
}

