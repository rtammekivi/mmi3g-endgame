/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN17CLwtPoiNameCursorC1EP17CLwtPoiResultList=0x08f25688 _ZN17CLwtPoiNameCursorD1Ev=0x08f256c4 _ZN15CLwtSpellSearchC1Ev=0x0939142c _ZN15CLwtSpellSearchD1Ev=0x0939144e */
#include "CLwtPoiSpellResult.h"
#include "CLwtLitAccess.h"
#include "CLwtPoiNameCursor.h"

class CLwtSpellSearch {
public:
    CLwtSpellSearch();
    ~CLwtSpellSearch();

    void open(CLwtPoiCategorieCursor *cursor, const char *text, void *characters, int mode) __asm__("FUN_093914b4");
    unsigned short getCharacters(unsigned short *characters, int amount) __asm__("FUN_093916d8");
    const char *getText() const __asm__("FUN_08f1aad0");
    int isUnique() const __asm__("FUN_08f1aae4");

private:
    int m_values[161];
};

void *getSpellCharacters(CLwtLitAccess *access) __asm__("FUN_08f094f8");

struct SLwtPoiSpellReply {
    enum { CharacterAmount = 256, TextSize = 120 };

    void init(void *characters) __asm__("FUN_08f0d5de");

    CNavDataQueue *m_queue;
    int m_4;
    int m_error;
    unsigned short m_characters[CharacterAmount];
    unsigned short m_amount;
    char m_text[TextSize];
    int m_isUnique;
    void *m_spellCharacters;
};

struct SLwtPoiAmountReply {
    CNavDataQueue *m_queue;
    int m_4;
    int m_error;
    int m_reserved[2];
    int m_amount;
};

int CLwtPoiSpellResult::handleResult(const CLwtPoiResultHandle &handle)
{
    int isHandled = 0;
    if (handle.getState() != CLwtPoiResultHandle::StateSearching) {
        SLwtPoiSpellReply *reply = (SLwtPoiSpellReply *)getResultMsg(m_request, sizeof *reply, -1);
        void *characters = getSpellCharacters(getLwtLitAccess());
        reply->init(characters);
        switch (handle.getState()) {
        case CLwtPoiResultHandle::StateFailed:
            reply->m_error = 1;
            break;
        case CLwtPoiResultHandle::StateCancelled:
            reply->m_error = 2;
            break;
        case CLwtPoiResultHandle::StateFinished: {
            CLwtSpellSearch search;
            CLwtPoiNameCursor cursor(handle.getList());
            if (cursor.open(m_request.getText())) {
                search.open(&cursor, m_request.getText(), characters, 9);
                reply->m_amount = search.getCharacters(reply->m_characters, SLwtPoiSpellReply::CharacterAmount);
                copyLitText(reply->m_text, search.getText(), sizeof reply->m_text);
                reply->m_isUnique = search.isUnique();
            }
            break;
        }
        }
        sendMessage(m_request, sizeof *reply);
        isHandled = 1;
    }
    return isHandled;
}

int CLwtPoiAmountResult::handleResult(const CLwtPoiResultHandle &handle)
{
    int isHandled = 0;
    if (handle.getState() != CLwtPoiResultHandle::StateSearching) {
        SLwtPoiAmountReply *reply = (SLwtPoiAmountReply *)getResultMsg(m_request, sizeof *reply, -1);
        if (reply) {
            reply->m_amount = 0;
            switch (handle.getState()) {
            case CLwtPoiResultHandle::StateFailed:
                reply->m_error = 1;
                break;
            case CLwtPoiResultHandle::StateCancelled:
                reply->m_error = 2;
                break;
            case CLwtPoiResultHandle::StateFinished: {
                const char *text = m_request.getText();
                if (!*text) {
                    reply->m_amount = handle.getList()->getAmount();
                } else {
                    short first = handle.getList()->select(text, 1);
                    if (first >= 0)
                        reply->m_amount = handle.getList()->findLast(text, first, 1) - first + 1;
                }
                break;
            }
            }
            sendMessage(m_request, sizeof *reply);
            isHandled = 1;
        }
    }
    return isHandled;
}
