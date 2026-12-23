/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 memset=0x0804b7cc _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN23CGMapLaneRecommendation10loadStylesER14CGMapStylePathiRK20CGMapStyleProperties=0x08d05250 */
#include "CGMapLaneRecommendation.h"
#include "CGMapStyleProperties.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *data, int value, unsigned size);
extern const char s_0982e930[] __asm__("s_0982e930");
extern const char s_0982e94c[] __asm__("s_0982e94c");
extern const char s_0982e950[] __asm__("s_0982e950");
extern const char s_0982e95c[] __asm__("s_0982e95c");
extern const char s_0982e96c[] __asm__("s_0982e96c");
extern const char s_0982e978[] __asm__("s_0982e978");
extern const char s_0982e984[] __asm__("s_0982e984");
extern const char s_0982e994[] __asm__("s_0982e994");
extern const unsigned laneTypes[6] __asm__("d_0982e918");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGMapLaneRecommendation::loadStyles(CGMapStylePath &path, int part, const CGMapStyleProperties &properties)
{
    char name[32];
    unsigned count = 0;
    const unsigned *data = 0;
    path.set(s_0982e94c, part);
    m_imageStyle = 0;
    m_shapeStyle = 0;
    if (!properties.data(path, &data, &count) || !data)
        return;
    m_version = *data;
    if (m_version == 2) {
        if (count * sizeof(unsigned) != sizeof(CGLaneShapeStyle))
            hbAssertFailed(895, s_0982e930);
        m_shapeStyle = (const CGLaneShapeStyle *)(data + 1);
        m_elements = 0;
        m_elementCount = 0;
        m_spacings = 0;
        m_spacingCount = 0;
        path.set(s_0982e950, part);
        if (properties.data(path, &data, &count) && data) {
            m_elements = (const CGLaneElement *)data;
            m_elementCount = count * sizeof(unsigned) / sizeof(CGLaneElement);
        }
        path.set(s_0982e95c, part);
        if (properties.data(path, &data, &count) && data) {
            m_spacings = (const CGLaneSpacing *)data;
            m_spacingCount = count * sizeof(unsigned) / sizeof(CGLaneSpacing);
        }
        return;
    }
    if (m_version > 1)
        return;
    if (count * sizeof(unsigned) != 28)
        hbAssertFailed(924, s_0982e930);
    m_imageStyle = (const CGLaneImageStyle *)(data + 1);
    memset(m_images, 0, sizeof(m_images));
    path.set(s_0982e96c, part);
    if (properties.data(path, &data, &count) && data) {
        if (count != HighlightCount * DirectionCount)
            hbAssertFailed(932, s_0982e930);
        int index = 0;
        for (int highlight = 0; highlight < HighlightCount; highlight++) {
            for (int direction = 0; direction < DirectionCount; direction++) {
                for (int type = TypeCount - 1; type >= 0; type--)
                    m_images[highlight][direction][type] = data[index];
                index++;
            }
        }
    } else {
        hbAssertFailed(951, s_0982e930);
    }
    for (int type = TypeCount - 1; type >= 0; type--) {
        sprintf(name, s_0982e978, laneTypes[type]);
        path.set(name, part);
        if (properties.data(path, &data, &count) && data) {
            if (count != HighlightCount * DirectionCount)
                hbAssertFailed(963, s_0982e930);
            int index = 0;
            for (int highlight = 0; highlight < HighlightCount; highlight++) {
                for (int direction = 0; direction < DirectionCount; direction++) {
                    m_images[highlight][direction][type] = data[index];
                    index++;
                }
            }
        }
    }
    memset(m_shapeImages, 0, sizeof(m_shapeImages));
    path.set(s_0982e984, part);
    if (properties.data(path, &data, &count) && data) {
        if (count != HighlightCount * ShapeCount)
            hbAssertFailed(984, s_0982e930);
        int index = 0;
        for (int highlight = 0; highlight < HighlightCount; highlight++) {
            int shape = 0;
            do {
                m_shapeImages[highlight][shape] = data[index];
                index++;
                shape++;
            } while (shape < ShapeCount);
        }
    }
    path.set(s_0982e994, part);
    if (properties.data(path, &data, &count) && data) {
        m_leftLineImage = data[0];
        m_rightLineImage = data[1];
    }
}
