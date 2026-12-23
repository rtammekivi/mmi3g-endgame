/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN17CLwtPhonemeReaderC1EP22CISLitDatabaseIteratorRK14CISLitLocation=0x08f1a848 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 sscanf=0x0804b4d8 */
#include "CLwtGetPoiDetails.h"
#include "CLwtGetDetails.h"
#include "CLwtLitAccess.h"
#include "CLwtPhonemeReader.h"
#include "lwtText.h"
#include "lwtTracing.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
int sscanf(const char *text, const char *format, ...);
}

struct SLwtDetailConfiguration {
    enum { AmountOfElements = 1, AmountOfKind = 2 };

    int m_0[7];
    int m_amountMode;
};

enum { ColumnType = 19, ColumnSubType = 22, ColumnArea = 34 };

unsigned currentPosition(int *segment, SLwtPosition *position, const char *caller) __asm__("FUN_08eabf20");
void mergeLwtDetails(const char *text, char *target, short size, const CISLitColumns *columns) __asm__("FUN_08f24d18");

extern const SLwtDetailConfiguration detailConfiguration __asm__("d_098749ac");
extern const char s_carPositionCaller[] __asm__("s_0991e7e8");
extern const char s_locationFormat[] __asm__("s_0991e80c");
extern const char s_openFailed[] __asm__("s_0991e814");
extern const char s_goToFailed[] __asm__("s_0991e850");
extern const char s_typeFormat[] __asm__("s_0991e880");
extern const char s_noResult[] __asm__("s_0991e884");

int CLwtGetPoiDetails::getCarPosition(SLwtPosition *position)
{
    int segment = 0;
    if (currentPosition(&segment, position, s_carPositionCaller) >> 1 & 1)
        return 1;
    *position = lwtNoPosition;
    return 0;
}

int CLwtGetPoiDetails::handleRequest(CNavDataQueue *queue)
{
    SLwtDetailsRequest *request = (SLwtDetailsRequest *)getRequest(queue);
    SLwtPhonemeReply *reply = (SLwtPhonemeReply *)getResultMessage(request, SLwtPhonemeReply::MaximumSize, 5);
    if (reply) {
        int size = 920;
        reply->init();
        memcpy(m_columns, &request->m_columns, sizeof *m_columns);
        int block;
        unsigned index;
        if (request->m_flags >> 10 & 1) {
            if (sscanf(request->m_identifier, s_locationFormat, &block, &index) == 2
                && getLwtLitAccess()->openLocation(&CISLitLocation(block, index), m_columns)) {
                reply->m_location.m_block = block;
                reply->m_location.m_index = index;
                if (getLwtLitAccess()->position(&reply->m_location, 0, 0)) {
                    const char *details = getLwtLitAccess()->getIterator()->getName();
                    if (details)
                        copyLitText(m_columns->m_text, details, sizeof m_columns->m_text);
                }
            } else {
                m_columns->m_type = 36;
            }
        } else {
            CISLitSearchMatch match;
            if (getLwtLitAccess()->search(&request->m_columns, 1) && getLwtLitAccess()->getResult(0, 0, 0, &match, 0, 0)) {
                unsigned long long types;
                if (getLwtLitAccess()->openResult(0, m_columns, &types, 1, 1)) {
                    memcpy(&reply->m_location, &match.m_first, 6);
                    if (!(request->m_flags >> 5 & 1) && !request->m_columns.m_columns[3].m_text[0]
                        && (request->m_columns.m_type == 23 || request->m_columns.m_type == 21) != 0)
                        getLwtLitAccess()->openLocation(&match.m_first, m_columns);
                } else {
                    lwtTrace(lwtTraceInfo, s_openFailed);
                    m_columns->m_type = 36;
                }
            } else {
                lwtTrace(lwtTraceInfo, s_goToFailed);
                m_columns->m_type = 36;
            }
        }
        if (m_columns->m_type != 36) {
            mergeLwtDetails(m_columns->m_text, reply->m_details, sizeof reply->m_details, m_columns);
            const SLwtCoordinates *area = (const SLwtCoordinates *)m_columns->getArea(ColumnArea);
            int column = m_columns->m_columns[ColumnSubType].m_text[0] ? ColumnSubType : ColumnType;
            int type;
            if (area && sscanf(m_columns->m_columns[column].m_text, s_typeFormat, &type) == 1) {
                reply->m_type = type;
                if (request->m_flags >> 5 & 1) {
                    getLwtText(reply->m_groupText, sizeof reply->m_groupText, 5000, request->m_columns.m_number, 0, 2);
                    getLwtText(reply->m_typeText, sizeof reply->m_typeText, 5000, request->m_columns.m_number, 0, 1);
                    getLwtText(reply->m_categoryText, sizeof reply->m_categoryText, 6000, request->m_columns.m_number, 2, type);
                }
                copyLitText(reply->m_name, m_columns->m_columns[column == ColumnType ? 21 : 23].m_text, sizeof reply->m_name);
                reply->m_position.m_x = area->m_x;
                reply->m_position.m_y = area->m_y;
                initScale(&reply->m_position);
                SLwtPosition position;
                if (getCarPosition(&position)) {
                    unsigned distance;
                    short direction;
                    initScale(&position);
                    measureDistance(&reply->m_position, &position, &distance, &direction);
                    reply->m_index = distance;
                    reply->m_language = direction;
                } else {
                    reply->m_index = 0;
                    reply->m_language = 0;
                }
                if (detailConfiguration.m_amountMode == SLwtDetailConfiguration::AmountOfElements) {
                    if (getLwtLitAccess()->position(&reply->m_location, 0, 0))
                        reply->m_amount = (unsigned short)getLwtLitAccess()->getIterator()->m_tileAmount;
                } else if (detailConfiguration.m_amountMode == SLwtDetailConfiguration::AmountOfKind) {
                    reply->m_amount = reply->m_type;
                } else {
                    reply->m_amount = 0;
                }
                CLwtPhonemeReader reader(m_iterator, reply->m_location);
                if (reader.read(reply->m_items, 2048, request->m_columns.m_number))
                    size = reader.setTexts(reply, request->m_columns.m_number);
                reply->m_isFound = 1;
            }
        }
        releaseResultMessage(request, size);
    } else {
        lwtTrace(lwtTraceInfo, s_noResult);
    }
    return 1;
}
