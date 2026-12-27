/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGMapNameD2Ev=0x0929fb34 _ZN17CGMapNameLineBaseC2Ev=0x09294028 _ZN13CGMapNameLineC1EP19SGMapNameLineSource=0x09295bec _ZN13CGMapNameLineD1Ev=0x0929481c _ZN13CGMapNameLineD0Ev=0x092947ac _ZTV13CGMapNameLine=0x09a000ac _ZTV17CGMapNameLineBase=0x09a0003c _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN18SGMapNameLineStyleC1Ev=0x092946d0 _ZN20SGMapNameLineElementC1Ev=0x09295c6c _ZN20SGMapNameLineElementD1Ev=0x092946ec _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGMapStyleTextureC1Ei=0x092afae4 _ZN13CGMapNameRectC1Ev=0x080bbd60 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 __fpscr_values=0x09a61230 */
#define MAPNAME_FILE "s_09a00120"
#define CHBSTRING_IMPL
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"
#include "CHBTrace.h"
struct CGMapPoiInfo {
    int m_type;
    CHBString m_name;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    int m_id;
    unsigned short m_element;
    unsigned long long m_tile;
    int m_44[5];
    int m_distance;
    int m_68[5];
};
#include "CGMapNameLine.h"

extern const CHBTraceInfo traceLineRelease __asm__("d_09d85c2c");
extern const char textLineName[] __asm__("s_09a00134");
extern const char textBeforeRemoving[] __asm__("s_09a00138");
extern const char textRemoved[] __asm__("s_09a00148");
extern const char textCentrePixel[] __asm__("s_09a00154");
extern const char textCentreGeo[] __asm__("s_09a0016c");
extern char lineNameBuffer[] __asm__("d_09d85c74");
extern const CHBTraceInfo traceLineUpdate __asm__("d_09d85c68");

int distanceToRect(const SGMapNamePoint &point, const SGMapNamePoint &origin, int width, int height) __asm__("FUN_0929fbaa");
const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");
int pathLength(const SGMapNamePoint *points, int count) __asm__("FUN_09294c30");

SGMapNameLineElement::~SGMapNameLineElement()
{
    if (m_letters)
        delete[] m_letters;
    m_letters = 0;
    m_next = 0;
}

const char *lineNameText(const unsigned *name)
{
    lineNameBuffer[0] = 0;
    if (name) {
        char *to = lineNameBuffer;
        while (*name)
            *to++ = *name++;
        *to = 0;
    }
    return lineNameBuffer;
}

void CGMapNameLine::clearElements(CGMapNameDrawContext *context)
{
    SGMapNameLineElement *element = m_elements;
    while (element) {
        if (context)
            element->m_target.release(context);
        SGMapNameLineElement *next = element->m_next;
        delete element;
        element = next;
    }
    m_elements = 0;
}

CGMapNameLine::~CGMapNameLine()
{
    m_text->destroy();
    clearElements(0);
    clearCandidates();
    if (m_texture.m_texture)
        hbAssertFailed(153, mapNameFile);
}

void CGMapNameLine::release(CGMapNameDrawContext *context)
{
    for (SGMapNameLineElement *element = m_elements; element; element = element->m_next)
        if (element->m_target.image())
            element->m_target.release(context);
    if (m_mode == 1) {
        if (m_texture.m_texture && context->m_textures) {
            context->m_textures->release(&m_texture);
            m_texture.m_texture = 0;
        }
        if (m_style)
            m_style->resetImages(context);
    }
}

void CGMapNameLine::resetImages(CGMapNameDrawContext *context)
{
    for (SGMapNameLineElement *element = m_elements; element; element = element->m_next) {
        element->m_target.forgetImage();
        element->m_target.release(context);
    }
}

static inline int isOutlined(const SGMapNameLineFont *font)
{
    return font && font->m_kind == 2;
}

static inline int isTextured(const SGMapNameLineFont *font)
{
    return font && font->m_kind == 3;
}

void CGMapNameLine::set(const SGMapNameLineSource &source)
{
    m_id = source.m_id;
    m_style = source.m_style;
    if (m_style) {
        const SGMapNameLineFont *font = m_style->m_font;
        m_flag2 = isOutlined(font) || isTextured(font);
        m_textSize.m_width = source.m_length;
        m_textSize.m_height = source.m_28;
        m_36 = source.m_minimumZoom;
        if (m_text->m_length > 199)
            hbAssertFailed(342, mapNameFile);
    }
}

int pathLength(const SGMapNamePoint *points, int count)
{
    int length = 0;
    if (points) {
        for (int i = count - 1; i > 0; i--) {
            int dx = points[i].m_x - points[i - 1].m_x;
            int dy = points[i].m_y - points[i - 1].m_y;
            if (dx < 0)
                dx = -dx;
            if (dy < 0)
                dy = -dy;
            int step = dy;
            if (step < dx)
                step = dx;
            length += step;
        }
    }
    return length;
}

void CGMapNameLine::boundingRect(CGMapNameRect &rect, CGMapNameContext *)
{
    rect = m_bounds;
}

void CGMapNameLine::move(const SGMapNamePoint &offset)
{
    if (!m_style)
        return;
    for (SGMapNameLineElement *element = m_elements; element; element = element->m_next) {
        if (element->m_letters) {
            for (unsigned char i = 0; i < m_text->m_length; i++) {
                if (!m_style->m_fonts->isRotated() || m_mode == 1)
                    element->m_letters[i].m_position += offset;
                element->m_letters[i].m_offset += offset;
            }
            m_bounds.move(offset);
            element->m_center += offset;
        }
    }
}

int CGMapNameLine::isSame(const SGMapNameLineSource &source)
{
    int isSame = 0;
    if (source.m_style == m_style)
        isSame = m_id == source.m_id;
    return isSame;
}

int CGMapNameLine::overlaps(CGMapNameContext *, const CGMapNameRect &rect)
{
    int isHit = 0;
    SGMapNameLineElement *element = m_elements;
    if (element) {
        do {
            isHit = element->m_bounds.overlaps(rect);
            element = element->m_next;
            if (!element)
                break;
        } while (!isHit);
    }
    return isHit;
}

int CGMapNameLine::distance(const SGMapNameLineElement *element, const SGMapNamePoint &point)
{
    unsigned short i = 0;
    int nearest = 0x7fffffff;
    if (element->m_letters) {
        for (; (i < m_text->m_length) & (nearest > 0); i++) {
            const SGMapNameLetter &letter = element->m_letters[i];
            int value = distanceToRect(point, letter.m_position, letter.m_width, letter.m_height);
            if (value < nearest)
                nearest = value;
        }
    }
    return nearest;
}

int CGMapNameLine::describe(CGMapPoiInfo *info, const SGMapNamePoint &point, int index)
{
    SGMapNameLineElement *element = m_elements;
    int isFound = 0;
    while (((index > 0) & (element != 0)) != 0) {
        element = element->m_next;
        index--;
    }
    if (element) {
        info->m_type = 1;
        info->m_name = CHBString(m_text->name());
        info->m_element = element->m_element;
        info->m_tile = (unsigned)element->m_tile;
        info->m_id = 0;
        info->m_distance = distance(element, point);
        isFound = 1;
    }
    return isFound;
}

static inline float magnitude(float value)
{
    return value < 0 ? -value : value;
}

CGMapNameLine::CGMapNameLine(SGMapNameLineSource *source)
    : m_text(source->m_text), m_36(0), m_elements(0), m_style(0), m_texture(0), m_scale(1.0f),
      m_offsetY(0), m_baseline(0), m_72(0), m_mode(2)
{
    source->m_text = 0;
}

SGMapNameLineElement::SGMapNameLineElement()
    : m_letters(0), m_anchor(0, 0), m_tile(0), m_element(0), m_70(0), m_next(0)
{
}

int CGMapNameLine::name5()
{
    return (int)m_text->name();
}

int CGMapNameLine::isElementVisible(CGMapNameContext *view, const SGMapNameLineElement &element)
{
    int isVisible = 0;
    if (element.m_letters && m_style) {
    SGMapNamePoint limit;
    view->displaySize(limit);
    int i = m_text->m_length - 1;
    int left = 0, top = 0, right = 0, bottom = 0;
    SGMapNamePoint from;
    SGMapNamePoint to;
    for (; i >= 0; i--) {
        if (m_style->m_fonts->isRotated() && m_mode != 1) {
            element.m_letters[i].extent(&left, &top, &right, &bottom);
            from.m_x = left;
            from.m_y = top;
            to.m_x = right;
            to.m_y = bottom;
        } else {
            from = element.m_letters[i].m_position;
            to.m_x = element.m_letters[i].right();
            to.m_y = element.m_letters[i].bottom();
        }
        view->context7(from);
        view->context7(to);
        if (from.m_x < limit.m_x && from.m_y < limit.m_y && to.m_x > 0 && to.m_y > 0) {
            isVisible = 1;
            break;
        }
    }
    }
    return isVisible;
}

int CGMapNameLine::elementAt(const SGMapNamePoint &from, const SGMapNamePoint &to)
{
    int found = -1;
    int index = 0;
    if (m_style) {
        for (SGMapNameLineElement *element = m_elements; ((element != 0) & (found == -1)) != 0; element = element->m_next, index++) {
            if (element->m_letters) {
                for (unsigned char i = 0; i < m_text->m_length; i++) {
                    SGMapNamePoint position = element->m_letters[i].m_position;
                    if (m_style->m_fonts->isRotated() && m_mode != 1)
                        position += element->m_letters[i].m_offset;
                    if (position.isWithin(from, to)) {
                        found = index;
                        break;
                    }
                }
            }
        }
    }
    return found;
}

class CGMapStyleStreetHandler {
public:
    CGMapStyleLineName *style(const SGMapStreetClass *street) __asm__("FUN_09268db4");

private:
    int m_0[16];
};

class CGMapNameStyle {
public:
    char m_0[1348];
    CGMapStyleStreetHandler m_streets;
};

static inline int isKind(const SGMapStreetClass *street, int kind)
{
    return street->m_kind == kind;
}

int CGMapNameLine::isShown(const SGMapStreetClass *const street, const CGMapNameContext *view)
{
    int isShown = 0;
    CGMapStyleLineName *style = view->m_style->m_streets.style(street);
    if (view->m_minimumPriority <= street->m_minimumPriority) {
        if (street->kind() != SGMapStreetClass::KindFerry && street->kind() != SGMapStreetClass::KindTunnel)
            if (style->isVisible() && style->isNamed())
                isShown = 1;
    }
    return isShown;
}

static inline void assign(float &target, const float &value)
{
    target = value;
}

int CGMapNameLine::update(CGMapNameContext *view, CGMapNameTileSource *tiles, SGMapNameLineSource *source, CGMapNameLineFilter *filter, int mode)
{
    CHBTrace trace(&traceLineUpdate);
    if (trace.isEnabled(8))
        trace.info(textLineName, lineNameText(m_text->name()));
    m_mode = mode;
    clearCandidates();
    m_candidates = source->m_candidates;
    source->m_candidates = 0;
    m_id = source->m_id;
    if (m_style && m_style->m_font && m_style->m_font->isTextured()) {
        updateTextured(view, tiles);
    } else {
        if (mode == 0) {
            if (m_textSize.width() > 0 && m_textSize.height() > 0)
                placeElement(view, tiles, filter);
            if (!m_elements)
                clearCandidates();
            else
                updateBounds();
        } else if (mode == 1)
            updateFaces(view, tiles);
    }
    m_72 = view->m_zoom;
    return m_elements != 0;
}

void CGMapNameLine::updateScale(CGMapNameContext *const view)
{
    unsigned short width = m_textSize.m_width;
    if (width) {
        float scale = m_textSize.m_width * view->scale();
        if (scale < 0)
            scale = -scale;
        assign(m_scale, scale / width);
        m_offsetY = -m_textSize.m_width * m_scale * 0.5f;
        m_baseline = 0;
        if (m_style && m_style->m_font && m_style->m_font->isTextured()) {
            SGMapNamePoint from;
            SGMapNamePoint size;
            SGMapNamePoint anchor;
            m_style->textExtent(&from, &size, &anchor);
            m_baseline = from.y() * m_scale;
        }
    }
}
