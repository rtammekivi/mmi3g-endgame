/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN11CADBSpellerC1EP19CADBSpellerListenerRKi=0x0888560c _ZN11CADBSpellerD0Ev=0x08884ee4 _ZN11CADBSpellerD1Ev=0x08884fb8 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN15CADBSpellerBaseC2Ev=0x08888dfc _ZN15CADBSpellerBaseD2Ev=0x08888e60 _ZN19CAddressbookQueriesC1Ei=0x088850b8 _ZN19CAddressbookQueriesD1Ev=0x0887ec60 _ZN21CAddressbookListEntryC1Ev=0x090731b8 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN23CAddressbookListEntriesC1Ev=0x0887ae9c _ZN23CAddressbookListEntriesD1Ev=0x0887d570 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV11CADBSpeller=0x09683ac4 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CADBSpeller.h"

extern const CHBTraceInfo traceCADBSpellerWindowSpellerChanged __asm__("d_09cff70c");
extern const CHBTraceInfo traceCADBSpellerRequestSpellerRemoveChar __asm__("d_09cff718");
extern const CHBTraceInfo traceCADBSpellerRequestStartSpeller __asm__("d_09cff730");
extern const CHBTraceInfo traceCADBSpellerGetSpellerList __asm__("d_09cff6d0");
extern const CHBTraceInfo traceCADBSpellerAddNextCharacter __asm__("d_09cff6e8");
extern const CHBTraceInfo traceCADBSpellerNotifyAboutSpellerResult __asm__("d_09cff6dc");
extern const CHBTraceInfo traceCADBSpellerRequestSpellerAddChars __asm__("d_09cff724");
extern const char s_09683b24[];
extern const char s_09683b50[];
extern const char s_09683b54[];
extern const char s_09683b5c[];
extern const char s_09683b78[];
extern const char s_09683b84[];
extern const char s_09683b98[];
extern const char s_09683bb0[];
extern const char s_09683bc8[];
extern const char s_09683be8[];
extern const char s_09683c04[];
extern const char s_09683c18[];
extern const char s_09683c34[];
extern const char s_09683c50[];
extern const char s_09683c60[];
extern const char s_09683c74[];
extern const char s_09683c84[];
extern const char s_09683ca0[];
extern const char s_09683cb4[];
extern const char s_09683cc4[];
extern const char s_09683cdc[];
extern const char s_09683cf4[];
extern const char s_09683d04[];
extern const char s_09683d18[];
extern const char s_09683d28[];
extern const char s_09683d44[];
extern const char s_09683d58[];
extern const char s_09683d68[];
extern const char s_09683d80[];
extern const char s_09683d98[];
extern const char s_09683db0[];
extern const char s_09683dcc[];
extern const char s_09683de8[];
extern const char s_09683e0c[];
extern const char s_09683e2c[];
extern const char s_09683e44[];
extern const char s_09683e64[];
extern const char s_09683e84[];
extern const char s_09683e88[];
extern const char s_09683ea0[];
extern const char s_09683eb8[];

extern const char noCharacters[] __asm__("s_09683b58");
extern const CHBString noText __asm__("d_09a6b4c0");
CHBDmsSqlClient *dmsSqlClient(const CHBString &name) __asm__("FUN_08f5b488");

CHBString characterText(const int &character) __asm__("FUN_0887d1cc");
int isCharacterIn(const int &character, const CHBString &s) __asm__("FUN_0887d1f4");
int characterAt(const CHBString &s, int index) __asm__("FUN_08077918");
CHBString &removeCharacters(CHBString &s, CHBStringIterator &at, unsigned n) __asm__("FUN_08078860");

unsigned CADBSpeller::commonLength(const CHBString &a, const CHBString &b)
{
    unsigned n = 0;
    while ((unsigned)a.length() > n && (unsigned)b.length() > n && characterAt(a, n) == characterAt(b, n))
        n++;
    return n;
}

CADBSpeller::~CADBSpeller()
{
    if (m_dms) {
        m_dms->disconnect(0, 0);
        m_dms = 0;
    }
    releaseView(m_windowView);
    releaseView(m_countView);
}

void CADBSpeller::windowSpellerChanged()
{
    CHBTrace trace(&traceCADBSpellerWindowSpellerChanged);
    m_window.clear();
    if (m_windowView->state() == 2)
        readListEntries(m_windowView, m_window);
    releaseView(m_windowView);
    m_busy = 0;
    m_listener->spellerResult(m_cta, 0, m_window, m_result.totalHits(0), m_result.validCharacters(), m_result.text(), 0);
    if (trace.isEnabled(64))
        trace.debug(s_09683b24, m_result.totalHits(0), m_result.text().c_str(),
                    m_result.validCharacters().c_str());
}

void CADBSpeller::valuesChanged(CHBDmsSqlView *view)
{
    if (view == m_windowView)
        windowSpellerChanged();
    else
        CADBSpellerBase::valuesChanged(view);
}

CHBString CADBSpeller::languageOf(int viewType)
{
    CHBString query(m_likeQueries.valueAt(m_likeQueries.find(viewType)));
    switch (viewType) {
    case VIEW_USB:
    case VIEW_SD_CARD_LEFT:
    case VIEW_SD_CARD_RIGHT:
        if (m_listener->language() == 3)
            query += s_09683b50;
        break;
    default:
        switch (m_listener->language()) {
        case 4:
            query += s_09683b54;
            break;
        case 3:
            query += s_09683b50;
            break;
        }
    }
    return query;
}

void CADBSpeller::requestSpellerRemoveChar()
{
    CHBTrace trace(&traceCADBSpellerRequestSpellerRemoveChar);
    if (m_busy) {
        m_listener->spellerResult(m_cta, 3, m_window, 0, noCharacters, noCharacters, 0);
    } else {
        m_busy = 1;
        if (m_history.count() > 0) {
            m_history.removeLast();
            if (m_history.count() > 0)
                m_input = m_history.last();
            else
                m_input = noCharacters;
        }
        CHBString language = languageOf(m_viewType);
        request(m_firstCharacterQueries.valueAt(m_firstCharacterQueries.find(m_viewType)), m_viewQueries.valueAt(m_viewQueries.find(m_viewType)), language, m_input);
    }
}

void CADBSpeller::requestStartSpeller(const EViewType &viewType, const int &listSize)
{
    CHBTrace trace(&traceCADBSpellerRequestStartSpeller);
    m_listSize = listSize;
    m_viewType = viewType;
    trace.info(s_09683b5c, viewType, listSize);
    if (m_busy) {
        m_listener->spellerResult(m_cta, 3, m_window, 0, noCharacters, noCharacters, 0);
    } else {
        m_busy = 1;
        m_input = noCharacters;
        m_shownLength = 0;
        m_pending = noText;
        m_history.clear();
        CHBString language = languageOf(viewType);
        request(m_firstCharacterQueries.valueAt(m_firstCharacterQueries.find(viewType)), m_viewQueries.valueAt(m_viewQueries.find(viewType)), language, m_input);
    }
}

CADBSpeller::CADBSpeller(CADBSpellerListener *listener, const int &cta)
    : m_dms(dmsSqlClient(s_09683b78)), m_listener(listener), m_cta(cta),
      m_firstCharacterQueries(6), m_likeQueries(6), m_viewQueries(6), m_listQueries(6), m_viewType(VIEW_ALL),
      m_windowView(0), m_countView(0), m_listSize(5), m_busy(0)
{
    m_firstCharacterQueries.insert(VIEW_ALL, s_09683b84);
    m_firstCharacterQueries.insert(VIEW_PHONE, s_09683b98);
    m_firstCharacterQueries.insert(VIEW_NAVI, s_09683bb0);
    m_firstCharacterQueries.insert(VIEW_TOP_DESTINATION, s_09683bc8);
    m_firstCharacterQueries.insert(VIEW_VOICE_TAG, s_09683be8);
    m_firstCharacterQueries.insert(VIEW_USB, s_09683c04);
    m_firstCharacterQueries.insert(VIEW_SD_CARD_LEFT, s_09683c18);
    m_firstCharacterQueries.insert(VIEW_SD_CARD_RIGHT, s_09683c34);

    m_likeQueries.insert(VIEW_ALL, s_09683c50);
    m_likeQueries.insert(VIEW_PHONE, s_09683c60);
    m_likeQueries.insert(VIEW_NAVI, s_09683c74);
    m_likeQueries.insert(VIEW_TOP_DESTINATION, s_09683c84);
    m_likeQueries.insert(VIEW_VOICE_TAG, s_09683ca0);
    m_likeQueries.insert(VIEW_USB, s_09683cb4);
    m_likeQueries.insert(VIEW_SD_CARD_LEFT, s_09683cc4);
    m_likeQueries.insert(VIEW_SD_CARD_RIGHT, s_09683cdc);

    m_viewQueries.insert(VIEW_ALL, s_09683cf4);
    m_viewQueries.insert(VIEW_PHONE, s_09683d04);
    m_viewQueries.insert(VIEW_NAVI, s_09683d18);
    m_viewQueries.insert(VIEW_TOP_DESTINATION, s_09683d28);
    m_viewQueries.insert(VIEW_VOICE_TAG, s_09683d44);
    m_viewQueries.insert(VIEW_USB, s_09683d58);
    m_viewQueries.insert(VIEW_SD_CARD_LEFT, s_09683d68);
    m_viewQueries.insert(VIEW_SD_CARD_RIGHT, s_09683d80);

    m_listQueries.insert(VIEW_ALL, s_09683d98);
    m_listQueries.insert(VIEW_PHONE, s_09683db0);
    m_listQueries.insert(VIEW_NAVI, s_09683dcc);
    m_listQueries.insert(VIEW_TOP_DESTINATION, s_09683de8);
    m_listQueries.insert(VIEW_VOICE_TAG, s_09683e0c);
    m_listQueries.insert(VIEW_USB, s_09683e2c);
    m_listQueries.insert(VIEW_SD_CARD_LEFT, s_09683e44);
    m_listQueries.insert(VIEW_SD_CARD_RIGHT, s_09683e64);
}

void CADBSpeller::getSpellerList()
{
    CHBTrace trace(&traceCADBSpellerGetSpellerList);
    if (m_listener->language() == 3 && m_input.length() != 0) {
        CHBVariantListBuilder builder(3, 1);
        CHBVariant value;
        CHBString pattern(m_input);
        toUpperCase(pattern);
        pattern += s_09683e84;
        value = m_input.left(1);
        builder.add(value);
        value = pattern;
        builder.add(value);
        value = m_listSize;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_windowView = m_dms->createView(this, m_listQueries.valueAt(m_listQueries.find(m_viewType)), 0, -1, 0, 0, &arguments, -1);
    } else {
        m_windowView = m_dms->createView(this, m_viewQueries.valueAt(m_viewQueries.find(m_viewType)), 0, m_listSize, 0, 4, 0, m_result.hits());
    }
}

void CADBSpeller::addNextCharacter()
{
    CHBTrace trace(&traceCADBSpellerAddNextCharacter);
    int length = m_input.length();
    int shown = m_shownLength;
    m_shownLength = length;
    CHBString added = m_input.mid(length - shown);
    unsigned common = commonLength(added, m_pending);
    if (m_pending.length() == common) {
        m_pending = noText;
        getSpellerList();
    } else if ((unsigned)added.length() > common) {
        m_pending = noText;
        getSpellerList();
    } else {
        CHBStringIterator start;
        start = m_pending.begin();
        removeCharacters(m_pending, start, common);
        int next = characterAt(m_pending, 0);
        if (trace.isEnabled(64))
            trace.debug(s_09683e88, characterText(next).c_str());
        if (isCharacterIn(next, m_result.validCharacters())) {
            m_input.append(characterText(next));
            m_history.append(m_input);
            CHBString language = languageOf(m_viewType);
            request(m_firstCharacterQueries.valueAt(m_firstCharacterQueries.find(m_viewType)), m_viewQueries.valueAt(m_viewQueries.find(m_viewType)), language, m_input);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_09683ea0, characterText(next).c_str());
            m_pending = noText;
            getSpellerList();
        }
    }
}

void CADBSpeller::notifyAboutSpellerResult(int error)
{
    CHBTrace trace(&traceCADBSpellerNotifyAboutSpellerResult);
    if (error == 0) {
        m_input = m_result.text();
        if (m_pending.length() != 0)
            addNextCharacter();
        else
            getSpellerList();
    } else {
        trace.error(s_09683eb8);
        getSpellerList();
    }
}

void CADBSpeller::requestSpellerAddChars(const CHBString &characters)
{
    CHBTrace trace(&traceCADBSpellerRequestSpellerAddChars);
    if (m_busy) {
        m_listener->spellerResult(m_cta, 3, m_window, 0, noCharacters, noCharacters, 0);
    } else {
        m_busy = 1;
        m_pending = characters;
        normalizeInitial(m_pending);
        m_shownLength = m_input.length();
        addNextCharacter();
    }
}
