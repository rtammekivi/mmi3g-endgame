/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc _ZN18CNavLocationTracerC1EPv=0x08ea05ec _ZTV18CNavLocationTracer=0x0987ef44 _ZN8CGtmTextC1Ev=0x0821116c _ZN14CSecBufferTextC1EPcj=0x082f66a4 _ZN8CSecTextC1Ev=0x08e7cad4 _ZN13CSignPostTextC1Ev=0x0821127c _ZN13CSignPostTextD1Ev=0x082112d4 _ZN11CNavPayloadC1Ev=0x0820f0c0 */
#pragma interface
#include "CNavCriteriaList.h"

extern "C" void *memset(void *target, int value, unsigned int size);

class CGtmText {
public:
    CGtmText();

    const char *getText() const __asm__("FUN_08e9d294");

private:
    int m_data[66];
};

class CSecBufferText {
public:
    CSecBufferText(char *buffer, unsigned int size);
    virtual const char *getText();

    int clear() __asm__("FUN_082f6690");
    int isEmpty() __asm__("FUN_08e7d1f4");
    int append(const char *text) __asm__("FUN_08e7d278");
    int print(int value, const char *format) __asm__("FUN_08e7d384");
    int printUnsigned(unsigned int value, const char *format) __asm__("FUN_08e7d3e4");

private:
    int m_4[2];
};

class CSecText {
public:
    CSecText();
    virtual const char *getText();

    int isEmpty() __asm__("FUN_082f8b68");

private:
    int m_4[65];
};

class CSignPostText {
public:
    CSignPostText();
    ~CSignPostText();

    unsigned int size() const __asm__("FUN_08e9e34c");
    int get(unsigned int index, int *id, const char **text) __asm__("FUN_08e9e468");
    unsigned int read(const char *data, unsigned int size) __asm__("FUN_08e9e76c");

private:
    int m_data[255];
};

template <unsigned int SIZE>
struct SClearedBuffer {
    SClearedBuffer() { memset(m_data, 0, SIZE); }

    char m_data[SIZE];
};

class CNavLocationTracer : public INavCriteriaTracer {
public:
    enum {
        SIGN_POST = 0x116,
        SEGMENT = 0x119,
        CONTAINER = 21
    };

    CNavLocationTracer(void *context);
    virtual void begin(const CNavCriteriaList *list) __asm__("FUN_08ea0868");
    virtual int trace(const CNavParameterView *parameter) __asm__("FUN_08ea0adc");
    virtual void end(const CNavCriteriaList *list) __asm__("FUN_08ea07c4");

    void traceName(const CNavParameterView *parameter, int criterion) __asm__("FUN_08ea0694");
    void traceSegment(const CNavPayload *payload) __asm__("FUN_08ea0754");
    void traceSignPost(const CNavPayload *payload) __asm__("FUN_08ea08ec");
    void traceContainer(const CNavParameterView *parameter, int criterion) __asm__("FUN_08ea0a0c");

private:
    CGtmText m_text;
    int m_count;
    int m_index;
    SClearedBuffer<384> m_lineBuffer;
    SClearedBuffer<384> m_signBuffer;
    CSecBufferText m_line;
    CSecBufferText m_signs;
    CSecText m_segments;
    void *m_context;
};

void navTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int readNameText(const CNavParameterView *parameter, CGtmText *text) __asm__("FUN_08e9fd60");

extern const char nameOpenText[] __asm__("s_0987ef58");
extern const char nameCloseLastText[] __asm__("s_0987ef60");
extern const char failedToGetDataAsStringText[] __asm__("s_0987ef6c");

extern const char locDescText[] __asm__("s_0987efa4");
extern const char signPostDescText[] __asm__("s_0987efb4");
extern const char emptyText[] __asm__("s_0987efc8");
extern const char emptyText2[] __asm__("s_0987ef64");
extern const char failedToGetSignPostText[] __asm__("s_0987efd0");
extern const char failedToDeserializeSignPostText[] __asm__("s_0987effc");
extern const char emptyText3[] __asm__("s_0987f028");
extern const char containerText[] __asm__("s_0987f030");
extern const char containerWithUnknownSelCritText[] __asm__("s_0987f040");
extern const char failedToGetContainerWithText[] __asm__("s_0987f064");
extern const char failedToGetSelcritForText[] __asm__("s_0987f090");
extern const char failedToGetDataTypeText[] __asm__("s_0987f0b4");

template <class TEXT>
static inline void traceText(void *context, TEXT &text)
{
    navTrace(context, text.getText());
}

CNavLocationTracer::CNavLocationTracer(void *context)
    : m_count(0),
      m_index(0),
      m_line(m_lineBuffer.m_data, sizeof(m_lineBuffer.m_data)),
      m_signs(m_signBuffer.m_data, sizeof(m_signBuffer.m_data)),
      m_context(context)
{
}

void CNavLocationTracer::traceName(const CNavParameterView *parameter, int criterion)
{
    if (readNameText(parameter, &m_text)) {
        m_line.print(criterion, nameOpenText);
        m_line.append(m_text.getText());
        m_index++;
        if (m_count == m_index)
            m_line.append(nameCloseLastText);
        else
            m_line.append(emptyText2);
    } else {
        navTrace(m_context, failedToGetDataAsStringText, criterion);
    }
}

void CNavLocationTracer::end(const CNavCriteriaList *list)
{
    if (m_context) {
        traceText(m_context, m_line);
        if (!m_signs.isEmpty())
            traceText(m_context, m_signs);
        if (!m_segments.isEmpty())
            traceText(m_context, m_segments);
    }
}

void CNavLocationTracer::begin(const CNavCriteriaList *list)
{
    if (m_context) {
        m_line.clear();
        m_count = list->getCount();
        m_index = 0;
        m_line.print(m_count, locDescText);
        m_signs.clear();
    }
}

void CNavLocationTracer::traceSignPost(const CNavPayload *payload)
{
    CSignPostText text;
    if (payload->getBlock()->m_length == text.read(payload->getBlock()->m_data, payload->getBlock()->m_length)) {
        m_signs.printUnsigned(text.size(), signPostDescText);
        for (unsigned int i = 0; i < text.size(); i++) {
            int id;
            const char *name;
            if (text.get(i, &id, &name)) {
                m_signs.print(id, emptyText);
                m_signs.append(name);
                m_signs.append(emptyText2);
            } else {
                navTrace(m_context, failedToGetSignPostText, i);
            }
        }
    } else {
        navTrace(m_context, failedToDeserializeSignPostText);
    }
}

void CNavLocationTracer::traceContainer(const CNavParameterView *parameter, int criterion)
{
    CNavPayload payload;
    if (parameter->getPayload(&payload)) {
        m_line.print(criterion, emptyText3);
        m_line.print(*payload.getLength(), containerText);
        switch (criterion) {
        case SIGN_POST:
            traceSignPost(&payload);
            break;
        case SEGMENT:
            traceSegment(&payload);
            break;
        default:
            navTrace(m_context, containerWithUnknownSelCritText, criterion);
            break;
        }
    } else {
        navTrace(m_context, failedToGetContainerWithText, criterion);
    }
}

int CNavLocationTracer::trace(const CNavParameterView *parameter)
{
    if (m_context) {
        int type = 0;
        int criterion = 0;
        if (parameter->getType(&type)) {
            if (parameter->getCriterion(&criterion)) {
                if (type == CONTAINER)
                    traceContainer(parameter, criterion);
                else
                    traceName(parameter, criterion);
            } else {
                navTrace(m_context, failedToGetSelcritForText, type);
            }
        } else {
            navTrace(m_context, failedToGetDataTypeText);
        }
    }
    return 1;
}
