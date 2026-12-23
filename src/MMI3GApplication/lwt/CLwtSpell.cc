/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CLwtSpell.h"
#include "CLwtLitAccess.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);

extern const char s_noCharacters[] __asm__("s_0991e8f4");

int CLwtSpell::handleRequest(CNavDataQueue *queue)
{
    SLwtColumnsRequest *request = (SLwtColumnsRequest *)getRequest(queue);
    SLwtSpellReply *reply = (SLwtSpellReply *)getResultMessage(request, sizeof *reply, SLwtSpellReply::Type);
    if (reply) {
        int isUtf8 = getLwtLitAccess()->isUtf8();
        int isValid = 0;
        reply->init(isUtf8);
        CISLitColumns *columns;
        if (getLwtLitAccess()->search(columns = &request->m_columns, 1)) {
            reply->m_amount = getLwtLitAccess()->getNextCharacters(columns, 0, reply->m_characters, SLwtSpellReply::CharacterAmount, 1);
            if (!reply->m_amount)
                lwtTrace(lwtTraceInfo, s_noCharacters);
            isValid = 1;
            if (reply->m_amount == 1 && reply->m_characters[0]) {
                char *text = columns->m_columns[request->m_columns.m_type].m_text;
                short length = strlen(text);
                do {
                    char encoded[8];
                    short size;
                    if (isUtf8) {
                        size = encodeUtf8(reply->m_characters[0], encoded);
                    } else {
                        size = 1;
                        encoded[0] = reply->m_characters[0];
                    }
                    if (length + size <= SLwtSpellReply::TextSize - 2) {
                        for (short i = 0; i < size; i++)
                            text[length++] = encoded[i];
                        text[length] = 0;
                    } else {
                        isValid = 0;
                        break;
                    }
                    isValid = getLwtLitAccess()->search(columns, 1);
                    if (!isValid)
                        break;
                    reply->m_amount = getLwtLitAccess()->getNextCharacters(columns, 0, reply->m_characters, SLwtSpellReply::CharacterAmount, 0);
                } while (length < SLwtSpellReply::TextSize && reply->m_amount == 1 && reply->m_characters[0]);
                if (length > SLwtSpellReply::TextSize)
                    isValid = 0;
            }
        }
        if (isValid) {
            copyLitText(reply->m_text, request->m_columns.m_columns[request->m_columns.m_type].m_text, sizeof reply->m_text);
            if (!reply->m_characters[0]) {
                reply->m_isComplete = 1;
                unsigned short *characters = reply->m_characters;
                for (unsigned short i = 1; i < reply->m_amount; i++)
                    characters[i - 1] = characters[i];
                reply->m_amount--;
            }
        } else {
            reply->m_amount = 0;
            reply->m_characters[0] = 0;
            reply->m_text[0] = 0;
        }
        releaseResultMessage(request, sizeof *reply);
    }
    return 1;
}
