/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN26CLwtPoiCategorieListCursorC1EP23CLwtPoiCategorieSpeller=0x08f1b8e8 _ZN26CLwtPoiCategorieListCursorD1Ev=0x08f1b92c _ZN22CLwtPoiCategorieWriterC1EP13CLwtListReplytPKc=0x08f1ad38 _ZN27CLwtPoiCategorieSpellCursorC1EP23CLwtPoiCategorieSpeller=0x08f1bd2c _ZN27CLwtPoiCategorieSpellCursorD1Ev=0x08f1bd68 _ZN15CLwtSpellSearchC1Ev=0x0939142c _ZN15CLwtSpellSearchD1Ev=0x0939144e */
#pragma interface

#include "CISLitDecodeTree.h"
#include "CLwtLitAccess.h"
#include "CLwtPoiCategorieList.h"
#include "lwtTracing.h"

extern const char noListCategory[] __asm__("s_09920e14");
extern const char noListReply[] __asm__("s_09920e4c");
extern const char noSpellCategory[] __asm__("s_09920e90");
extern const char noSpellReply[] __asm__("s_09920ec4");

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

struct SLwtPoiListRequest {
    enum { FlagBackward = 1 };

    int m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_values[2];
    CLwtColumns m_columns;
    unsigned m_sortFlags;
    unsigned m_flags;
    char m_text[124];
    int m_isBackward;
    int m_reserved[132];
    int m_isComplete;
};

struct SLwtPoiSpellReply {
    enum { Type = 2, CharacterAmount = 256, TextSize = 120 };

    void init(int error) __asm__("FUN_08f0d5de");

    int m_values[3];
    unsigned short m_characters[CharacterAmount];
    unsigned short m_amount;
    char m_text[TextSize];
    int m_isUnique;
    int m_error;
};

void *createLwtReply(CNavDataQueue *queue, int size, int type) __asm__("FUN_08f07c6c");

int CLwtPoiCategorieSpeller::writeList(void *message)
{
    SLwtPoiListRequest *request = (SLwtPoiListRequest *)message;
    int size = 0;
    CLwtListReply *reply = (CLwtListReply *)createLwtReply(m_queue, CLwtListReply::getMaximumSize(), 0);
    if (reply) {
        reply->init(request->m_job, request->m_handle);
        if (prepareSearch(&request->m_columns)) {
            if (buildList(&request->m_columns, request->m_isComplete)) {
                int isSorted = request->m_sortFlags >> 7 & 1;
                int hasLocations = request->m_flags & 1;
                int isLocated = request->m_flags >> 9 & 1;
                if (hasLocations && !m_hasLocations)
                    readLocations();
                CLwtPoiCategorieListCursor cursor(this);
                if (cursor.open(m_name, m_amount, isSorted)) {
                    CLwtPoiCategorieWriter writer(reply, m_amount, request->m_text);
                    CLwtPoiCategorieWriter::setOptions(hasLocations, isLocated);
                    writer.writeList(&cursor, request->m_isBackward);
                    reply->setHasNext(writer.getHasNext());
                    reply->setHasPrevious(writer.getHasPrevious());
                    reply->getSize();
                }
            }
        } else {
            lwtTrace(lwtTraceInfo, noListCategory);
        }
        size = reply->getSize();
    } else {
        lwtTrace(lwtTraceInfo, noListReply);
    }
    return size;
}

int CLwtPoiCategorieSpeller::spell(void *message)
{
    SLwtPoiListRequest *request = (SLwtPoiListRequest *)message;
    SLwtPoiSpellReply *reply = (SLwtPoiSpellReply *)createLwtReply(m_queue, sizeof *reply, SLwtPoiSpellReply::Type);
    if (reply) {
        reply->init(0);
        if (prepareSearch(&request->m_columns)) {
            if (buildList(&request->m_columns, request->m_isComplete)) {
                CLwtSpellSearch search;
                CLwtPoiCategorieSpellCursor cursor(this);
                if (cursor.open(m_name)) {
                    search.open(&cursor, m_name, getSpellCharacters(getLwtLitAccess()), 0);
                    reply->m_amount = search.getCharacters(reply->m_characters, SLwtPoiSpellReply::CharacterAmount);
                    copyLitText(reply->m_text, search.getText(), sizeof reply->m_text);
                    reply->m_isUnique = search.isUnique();
                }
            }
        } else {
            lwtTrace(lwtTraceInfo, noSpellCategory);
        }
    } else {
        lwtTrace(lwtTraceInfo, noSpellReply);
    }
    return reply ? sizeof *reply : 0;
}
