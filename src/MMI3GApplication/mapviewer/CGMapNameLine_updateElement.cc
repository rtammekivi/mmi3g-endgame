/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN19CGNamingTileDataPtrC1Ev=0x0925a5d0 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"
#include "CGMapNamePlaces.h"
#include "CGMapNameTiles.h"

extern const CHBTraceInfo traceUpdateElement __asm__("d_09d85c38");
extern const char textUpdateElement[] __asm__("s_09a0027c");
extern const char textOccupied[] __asm__("s_09a0028c");
extern const char textPlaced[] __asm__("s_09a0029c");
extern const char textNotPlaced[] __asm__("s_09a002ac");
extern const char textOutside[] __asm__("s_09a002cc");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");
void projectLine(CGMapNameContext *view, unsigned *count) __asm__("FUN_09295a80");

static inline unsigned short pointCount(const CGNamingTileDataPtr &tile, unsigned short shape)
{
    return tile.geometry()->pointCount(shape);
}

static inline unsigned short readLine(const CGNamingTileDataPtr &tile, unsigned short shape, unsigned short count, SGMapNameShapePoint *points)
{
    return readPoints(tile.geometry(), shape, 0, 0, count, points);
}

static inline CGMapCollision *collisionOf(const CGMapNameContext *view)
{
    return view->m_collision;
}

int CGMapNameLine::updateElement(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameTileSource *const tiles, int isMoved, unsigned changes,
                                 SGMapNameLineSource *source, int mode)
{
    CHBTrace trace(&traceUpdateElement);
    if (trace.isEnabled(8))
        trace.info(textUpdateElement, lineNameText(m_text->name()), id());
    if (!source) {
        removeCandidates(tiles);
        if (!m_candidates) {
            clearElements(context);
            return 0;
        }
    } else {
        clearCandidates();
        m_candidates = source->m_candidates;
        source->m_candidates = 0;
    }
    if (isMoved == 1 && m_style) {
        if (m_elements) {
            if (changes & 6) {
                clearElements(context);
            } else if (view->bufferRect().contains(m_elements->m_20)) {
                if (m_style->kind() == 3) {
                    SGMapNamePoint position(&m_elements->m_20);
                    view->toDisplay(position);
                    SGMapNamePoint from;
                    SGMapNamePoint size;
                    SGMapNamePoint anchor;
                    int baseline = 0;
                    m_style->textExtent(&from, &size, &anchor);
                    if (from.x() && from.y())
                        baseline = anchor.y() - size.y();
                    baseline -= m_36;
                    int half = m_textSize.width() / 2;
                    if (view->m_collision->check(position.x() - half, position.y() - m_textSize.height() - baseline, position.x() + half,
                                                 position.y() - baseline, m_type, -1, -1, 0, 0, 0)
                        != CGMapCollision::ResultOccupied) {
                        m_elements->m_bounds = CGMapNameRect(position - SGMapNamePoint(m_textSize.width() / 2, m_textSize.height()), m_textSize);
                        m_elements->m_center = position;
                        updateScale(view);
                    } else {
                        trace.info(textOccupied);
                        clearElements(context);
                    }
                } else {
                    SGMapNamePoint from(&m_elements->m_20);
                    SGMapNamePoint to(&m_elements->m_28);
                    view->toDisplay(from);
                    view->toDisplay(to);
                    if (placeCentered(view, m_elements, (int)collisionOf(view), from, to)) {
                        trace.info(textPlaced);
                    } else {
                        trace.info(textNotPlaced);
                        clearElements(context);
                    }
                }
            } else {
                trace.info(textOutside);
                clearElements(context);
            }
        }
    } else {
        if (m_elements) {
            CGNamingTileDataPtr tile;
            if (m_style && m_style->isVisible() && m_style->isNamed() && tiles->isAvailable(m_elements->m_tile)
                && ((tile = tiles->tile(m_elements->m_tile)).isValid() && tiles) != 0) {
                if (m_style->isDecorated()) {
                    if (m_elements->m_letters && m_style->layoutText(m_text->name(), m_elements->m_letters, 0)) {
                        SGMapNamePoint from;
                        SGMapNamePoint size;
                        SGMapNamePoint anchor;
                        m_style->textExtent(&from, &size, &anchor);
                        SGMapNamePoint position(&m_elements->m_20);
                        view->toDisplay(position);
                        if (!moveLetters(view, position, *(const SGMapNameSize *)&from, size, anchor, m_elements, m_elements->m_letters))
                            clearElements(context);
                    } else {
                        clearElements(context);
                    }
                } else {
                    int isKept = 0;
                    if ((changes & 23) == 1 && m_style->m_fonts->isRotated()) {
                        int i = m_text->m_length;
                        int delta = view->rotation() - (short)m_elements->m_70;
                        int turn = delta < 0 ? -delta : delta;
                        if (turn > 180)
                            turn = 360 - turn;
                        for (i--; i >= 0; i--) {
                            SGMapNamePoint position(&m_elements->m_letters[i].m_8);
                            view->context4(position);
                            m_elements->m_letters[i].m_offset = position;
                            m_elements->m_letters[i].m_44 = m_elements->m_letters[i].m_48 + delta;
                            if (m_elements->m_letters[i].m_44 < 0)
                                m_elements->m_letters[i].m_44 += 360;
                            if (m_elements->m_letters[i].m_44 > 359)
                                m_elements->m_letters[i].m_44 %= 360;
                        }
                        isKept = 1;
                        if (turn > m_style->maximumTurn()) {
                            unsigned rotated = 0;
                            for (i = m_text->m_length - 1; i >= 0; i--) {
                                if (m_elements->m_letters[i].m_44 > 90 && m_elements->m_letters[i].m_44 < 270) {
                                    rotated++;
                                    if (rotated > m_text->m_length / 2) {
                                        isKept = 0;
                                        break;
                                    }
                                }
                            }
                        }
                        if (isKept)
                            isKept = checkCollisions(view->m_collision) != CGMapCollision::ResultOccupied;
                    }
                    if (!isKept) {
                        pthread_mutex_lock(&lineBufferMutex);
                        unsigned count = pointCount(tile, m_elements->m_element);
                        allocateLineBuffers(count);
                        if (lineGeoPoints) {
                            count = readLine(tile, m_elements->m_element, lineBufferSize, lineGeoPoints);
                            if (count > lineBufferSize)
                                count = lineBufferSize;
                            projectLine(view, &count);
                            short turn = m_elements->m_70 - view->rotation();
                            if (turn < 0)
                                turn = -turn;
                            if (turn > 180)
                                turn = 360 - turn;
                            int isTurned = turn > m_style->maximumTurn();
                            if (!placeAlong(view, count, m_elements->m_element, m_elements->m_tile, m_elements, changes, &m_elements->m_style, 1, 0,
                                            isTurned, mode)) {
                                m_elements->m_style.m_0 ^= 1;
                                if (m_elements->m_style.m_4 == 0)
                                    m_elements->m_style.m_4 = 2;
                                else if (m_elements->m_style.m_4 == 2)
                                    m_elements->m_style.m_4 = 0;
                                if (!placeAlong(view, count, m_elements->m_element, m_elements->m_tile, m_elements, changes, &m_elements->m_style, 1,
                                                0, 1, 0))
                                    clearElements(context);
                            }
                        }
                        pthread_mutex_unlock(&lineBufferMutex);
                    }
                }
            } else {
                clearElements(context);
            }
        }
        if (!m_elements)
            placeElement(view, tiles, 0);
    }
    if (!m_elements) {
        if (source) {
            source->m_candidates = m_candidates;
            m_candidates = 0;
        } else if (changes != 1) {
            clearCandidates();
        }
    } else if (!isMoved && (changes >> 2 & 1) && !view->isPerspective() && !isElementVisible(view, *m_elements)) {
        clearElements(context);
    }
    m_72 = view->m_zoom;
    return m_elements != 0;
}
