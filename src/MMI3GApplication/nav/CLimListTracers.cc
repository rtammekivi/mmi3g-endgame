/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN8CGtmTextC1Ev=0x0821116c sscanf=0x0804b4d8 */
#include "CLim.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const char s_position[] __asm__("s_0991d8a4");
extern const char s_selectionCriterion[] __asm__("s_0991d8ac");

int readNameId(CRequestItem *item, int *id) __asm__("FUN_08e9f1c4");
int readNameText(CRequestItem *item, CGtmText *text) __asm__("FUN_08e9fd60");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");

class CLimTracer {
public:
    void *m_table;
};

class CLimKindTracer : public CLimTracer {
public:
    int trace(CRequestItem *item) __asm__("FUN_08f06588");

private:
    bool isKind(int kind) const { return kind == m_kind; }

    int m_isFound;
    int m_kind;
};

class CLimEmptyTracer : public CLimTracer {
public:
    int trace(CRequestItem *item) __asm__("FUN_08f066d0");

private:
    int m_isEmpty;
    int m_kind;
};

class CLimPositionTracer : public CLimTracer {
public:
    int trace(CRequestItem *item) __asm__("FUN_08f06620");

private:
    int m_kind;
    int m_x;
    int m_y;
    int m_isFound;
};

class CLimStartTracer : public CLimTracer {
public:
    int trace(CRequestItem *item) __asm__("FUN_08f06740");

private:
    int m_isStart;
    int m_isDone;
    int m_isForward;
};

int CLimKindTracer::trace(CRequestItem *item)
{
    int kind;
    readNameId(item, &kind);
    m_isFound = isKind(kind);
    return isKind(kind) ^ 1;
}

int CLimPositionTracer::trace(CRequestItem *item)
{
    int kind;
    readNameId(item, &kind);
    if (kind != m_kind)
        return 1;
    CGtmText text;
    readNameText(item, &text);
    int longitude;
    int latitude;
    if (sscanf(text.getText(), s_position, &longitude, &latitude) == 2)
        convertCoordinates(5, longitude, latitude, 3, &m_x, &m_y);
    m_isFound = 1;
    return 0;
}

int CLimEmptyTracer::trace(CRequestItem *item)
{
    int kind;
    readNameId(item, &kind);
    if (kind != m_kind)
        return 1;
    CGtmText text;
    readNameText(item, &text);
    m_isEmpty = !*text.getText();
    return 0;
}

int CLimStartTracer::trace(CRequestItem *item)
{
    int kind;
    readNameId(item, &kind);
    CGtmText text;
    readNameText(item, &text);
    navTrace(&limTrace, 2, s_selectionCriterion, kind, text.getText());
    if (m_isStart) {
        if ((kind == 2 || kind == 6) != 0) {
            m_isDone = 1;
            m_isStart = 0;
        } else if (kind == 3) {
            m_isStart = 0;
            m_isDone = 1;
            m_isForward = 0;
        }
    }
    return 1;
}
