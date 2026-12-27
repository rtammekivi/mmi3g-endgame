/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CMostEventReceiverC2Ev=0x080b44a4 _ZN18CMostEventReceiverD2Ev=0x080b43a4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN25CGMostFileResourceLocatorC1EP27CGFileResourceAdministrator=0x080b4708 _ZN25CGMostFileResourceLocatorD1Ev=0x080b4444 _ZN25CGMostFileResourceLocatorD0Ev=0x080b43cc _ZTV25CGMostFileResourceLocator=0x093ddd0c _ZN12CGMostStreamC1ERKS_=0x0807d454 _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN9CHBStringC1EPKcj=0x08078018 _ZN12CGMostStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#define CHBSTRING_SIZED_CTOR
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMostFileResourceLocator.h"
#include "CGFileResourceAdministrator.h"
#include "CGHydraServer.h"
#include "CGFileResource.h"
#include "CBlockIterator.h"

enum CGMostReason {
    MostReasonReply = 1,
    MostReasonStatus = 2,
    MostReasonResult = 7,
    MostReasonConnect = 11,
    MostReasonDisconnect = 12
};

enum CGMostFunctionIdentifier {
    MostFunctionState = 0x23c,
    MostFunctionDatabaseUpdate = 0xf80,
    MostFunctionDatabaseLocation = 0xf81
};

class CGMostStarter {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int instance();
};

CGMostStarter *mostStarter() __asm__("FUN_0818228c");

extern const CGnTraceContext traceDestroy __asm__("d_093de20c");
extern const CGnTraceContext traceCreate __asm__("d_093de224");
extern const CGnTraceContext traceRequest __asm__("d_093de230");
extern const CGnTraceContext traceFound __asm__("d_093de218");
extern const CGnTraceContext traceProcessOperable __asm__("d_093de23c");
extern const CGnTraceContext traceProcessEvent __asm__("d_093de248");
extern const CGnTraceContext traceProcessTimer __asm__("d_093de254");
extern const char textDestroy[] __asm__("s_093dddc8");
extern const char textCreate[] __asm__("s_093ddf20");
extern const char textFound[] __asm__("s_093dde0c");
extern const char textDescription[] __asm__("s_093dde38");
extern const char textCanNotInstantiate[] __asm__("s_093ddf40");
extern const char textLocatorNotNull[] __asm__("s_093ddf70");
extern const char textRequest[] __asm__("s_093ddfb0");
extern const char textOperable[] __asm__("s_093de034");
extern const char textInoperable[] __asm__("s_093de040");
extern const char textLocatorState[] __asm__("s_093de04c");
extern const char textConnect[] __asm__("s_093de090");
extern const char textDisconnect[] __asm__("s_093de0b0");
extern const char textFalse[] __asm__("s_093de0d4");
extern const char textError[] __asm__("s_093de0dc");
extern const char textUpdate[] __asm__("s_093de114");
extern const char textEmpty[] __asm__("s_093de15c");
extern const char textUnknownFunction[] __asm__("s_093de160");
extern const char textUnknownReason[] __asm__("s_093de19c");
extern const char textTimeout[] __asm__("s_093de1d8");

CGMostFileResourceLocator::CGMostFileResourceLocator(CGFileResourceAdministrator *administrator)
    : m_administrator(administrator),
      m_proxy(CGMostNavigationProxy::create(mostStarter()->instance(), this, 0)), m_timer(this), m_connected(0),
      m_operable(0)
{
    CGnTraceNull trace;
}

CGMostFileResourceLocator::~CGMostFileResourceLocator()
{
    CGnTraceNull trace;
    m_connected = 0;
    m_operable = 0;
}

bool CGMostFileResourceLocator::create(CGFileResourceAdministrator *administrator, CGMostFileResourceLocator *&locator)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnInfo, (textCreate));
    locator = new CGMostFileResourceLocator(administrator);
    if (!locator) {
        GN_ASSERT(&traceCreate, GnFatal, 91, textLocatorNotNull, (textCanNotInstantiate));
        return false;
    }
    locator->m_proxy->connect();
    return true;
}

void CGMostFileResourceLocator::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnInfo, (textDestroy));
    delete this;
}

void CGMostFileResourceLocator::processEvent(CGMostEvent *event)
{
    CGnTraceScope trace(&traceProcessEvent);
    CGMostMessage &message = event->m_message;
    switch (message.m_reason) {
    case MostReasonConnect:
        GN_TRACE(&traceProcessEvent, GnInfo, (textConnect));
        m_connected = 1;
        m_proxy->state()->setNotification();
        m_proxy->state()->addHandler(this);
        m_proxy->databaseUpdate()->setNotification();
        m_proxy->databaseUpdate()->addHandler(this);
        m_proxy->databaseLocation()->addHandler(this);
        break;
    case MostReasonDisconnect:
        GN_TRACE(&traceProcessEvent, GnInfo, (textDisconnect));
        processOperable(0);
        m_connected = 0;
        m_proxy->databaseLocation()->removeHandler(this);
        m_proxy->databaseUpdate()->removeHandler(this);
        m_proxy->databaseUpdate()->clearNotification();
        m_proxy->state()->removeHandler(this);
        m_proxy->state()->clearNotification();
        break;
    case 0:
    case 4:
    case 8:
    case 9:
    case 10:
    case 14:
    case 24:
        GN_ASSERT(&traceProcessEvent, GnError, 166, textFalse, (textError, message.m_reason, message.m_function));
        if (message.m_function == MostFunctionDatabaseLocation)
            m_proxy->databaseLocation()->error();
        break;
    case MostReasonReply:
    case MostReasonStatus:
    case MostReasonResult:
        if (message.m_function == MostFunctionState) {
            GN_DEBUG();
            switch (m_proxy->state()->m_state.value()) {
            case 2:
                processOperable(1);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 132:
                processOperable(0);
                break;
            }
        } else if (message.m_function == MostFunctionDatabaseUpdate) {
            CGMostDatabaseUpdate *update = m_proxy->databaseUpdate();
            unsigned short database = update->m_database.value();
            int insertion = update->m_insertion.value();
            unsigned char location = update->m_location.value();
            GN_TRACE(&traceProcessEvent, GnInfo, (textUpdate, database, insertion, location));
            if (insertion)
                processOperable(1);
            m_administrator->check();
            updateResourceNamePatterns();
        } else if (message.m_function == MostFunctionDatabaseLocation) {
            CGMostDatabaseLocation *location = m_proxy->databaseLocation();
            GN_DEBUG();
            m_timer.stop();
            m_namePattern = CHBString(textEmpty);
            CGMostStream stream(location->m_locations.value());
            found(stream);
            request();
        } else {
            GN_ASSERT(&traceProcessEvent, GnWarning, 260, textFalse,
                      (textUnknownFunction, message.m_function, message.m_reason));
        }
        break;
    default:
        GN_ASSERT(&traceProcessEvent, GnWarning, 268, textFalse, (textUnknownReason, message.m_reason, message.m_function));
        break;
    }
}

void CGMostFileResourceLocator::processEvent(CHBTimerEvent *event)
{
    CGnTraceScope trace(&traceProcessTimer);
    if (!m_namePattern.isEmpty()) {
        GN_TRACE(&traceProcessTimer, GnInfo, (textTimeout, m_namePattern.c_str()));
        if (m_namePatterns.indexOf(m_namePattern) < 0)
            m_namePatterns.insert(m_namePatterns.count(), 1, &m_namePattern);
        m_namePattern = CHBString(textEmpty);
        request();
    }
}

void CGMostFileResourceLocator::processOperable(int operable)
{
    CGnTraceScope trace(&traceProcessOperable);
    if (operable == m_operable)
        return;
    m_operable = operable;
    GN_TRACE(&traceProcessOperable, GnInfo, (textLocatorState, m_operable ? textOperable : textInoperable));
    if (m_operable)
        updateResourceNamePatterns();
}

void CGMostFileResourceLocator::updateResourceNamePatterns()
{
    CGnTraceNull trace;
    const CHBStringList &patterns = m_administrator->m_server->m_resourceNamePatterns;
    for (int i = 0; i < patterns.count(); i++) {
        const CHBString &pattern = patterns[i];
        if (m_namePatterns.indexOf(pattern) < 0)
            m_namePatterns.insert(m_namePatterns.count(), 1, &pattern);
    }
    request();
}

static inline int isSeparator(int c)
{
    return c == '/' || c == '\\';
}

void CGMostFileResourceLocator::found(const CGMostStream &stream)
{
    CGnTraceScope trace(&traceFound);
    CBlockIterator iterator(stream.data(), stream.size());
    unsigned count = iterator.readUInt32();
    GN_TRACE(&traceFound, GnInfo, (textFound, count));
    for (unsigned i = 0; i < count; i++) {
        CGFileResourceDescription description;
        description.m_type = iterator.readChar();
        char type;
        const char *text;
        unsigned length;
        iterator.readString(type, text, length);
        description.m_fileName = CHBString(text, length);
        iterator.readString(type, text, length);
        description.m_name = CHBString(text, length);
        if (description.m_name.isEmpty() && !description.m_fileName.isEmpty()) {
            int position = description.m_fileName.length() - 1;
            for (;; position--) {
                if (isSeparator(description.m_fileName.at(position)) || !position)
                    break;
            }
            description.m_name = description.m_fileName.mid(description.m_fileName.length() - position - 1);
        }
        description.m_offset = iterator.readUInt64();
        description.m_size = iterator.readUInt64();
        iterator.readUInt16();
        iterator.readChar();
        iterator.readChar();
        GN_TRACE(&traceFound, GnInfo,
                 (textDescription, description.m_name.c_str(), (unsigned)(description.m_size >> 32),
                  (unsigned)description.m_size, description.m_fileName.c_str(),
                  (unsigned)((unsigned long long)description.m_offset >> 32), (unsigned)description.m_offset));
        m_administrator->open(description);
    }
}

void CGMostFileResourceLocator::request()
{
    CGnTraceScope trace(&traceRequest);
    if (!m_operable)
        return;
    if (m_namePattern.length())
        return;
    if (m_namePatterns.count() == 0)
        return;
    m_namePattern = m_namePatterns[0];
    m_namePatterns.remove(0, 0);
    GN_TRACE(&traceRequest, GnInfo, (textRequest, m_namePattern.c_str()));
    CGMostDatabaseLocation *location = m_proxy->databaseLocation();
    location->setNamePattern(m_namePattern);
    location->prepare();
    location->send(2);
    m_timer.start(2500, 1);
}
