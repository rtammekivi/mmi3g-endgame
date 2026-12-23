/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN17CLwtPhonemeReaderC1EP22CISLitDatabaseIteratorRK14CISLitLocation=0x08f1a848 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CLwtPoiDetailResult.h"
#include "CLwtLitAccess.h"
#include "CLwtPhonemeReader.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

struct SLwtDetailConfiguration {
    enum { AmountOfElements = 1, AmountOfKind = 2 };

    int m_0[7];
    int m_amountMode;
};

extern const SLwtDetailConfiguration detailConfiguration __asm__("d_098749ac");

int CLwtPoiDetailResult::isFinished(const SLwtPoiRequest &request, int isActive)
{
    SLwtPoiDetailJob *job = addDetailJob(request);
    if (job) {
        copyLitText(job->m_name, request.getText(), sizeof job->m_name);
        job->m_country = request.m_country;
    }
    return job != 0;
}

CLwtPoiResultEntry *CLwtPoiDetailResult::findEntry(const char *name, const CLwtPoiResultList *list, unsigned short amount)
{
    CLwtPoiResultEntry *entry = list->getEntries();
    unsigned short i;
    for (i = 0; i < amount; i++, entry++) {
        if (!compareLitText(entry->m_name, name))
            break;
    }
    return i < amount ? entry : 0;
}

int CLwtPoiDetailResult::sendDetails(int error, const CLwtPoiResultEntry *entry, const SLwtPoiDetailJob *job)
{
    SLwtPhonemeReply *reply = (SLwtPhonemeReply *)getResultMsg(m_request, SLwtPhonemeReply::MaximumSize, job->m_handle);
    if (reply) {
        int size = sizeof *reply;
        reply->init();
        reply->m_error = error;
        if (!error) {
            if (entry) {
                reply->m_type = entry->getType();
                reply->m_position = entry->m_position;
                reply->m_index = entry->getIndex();
                reply->m_language = entry->getLanguage();
                memcpy(&reply->m_location, &entry->getLocation(), 6);
                if (detailConfiguration.m_amountMode == SLwtDetailConfiguration::AmountOfElements)
                    reply->m_amount = entry->getElementAmount();
                else if (detailConfiguration.m_amountMode == SLwtDetailConfiguration::AmountOfKind)
                    reply->m_amount = entry->getKind();
                copyLitText(reply->m_name, job->m_name, sizeof reply->m_name);
                copyLitText(reply->m_details, entry->getDetails(), sizeof reply->m_details);
                copyLitText(reply->m_typeText, m_builder.getTypeText(), sizeof reply->m_typeText);
                copyLitText(reply->m_groupText, m_builder.getGroupText(), sizeof reply->m_groupText);
                copyLitText(reply->m_categoryText, entry->m_text, sizeof reply->m_categoryText);
                CLwtPhonemeReader reader(getLwtLitAccess()->getIterator(), entry->getLocation());
                if (reader.read(reply->m_items, SLwtPhonemeReply::PhonemeSize, job->m_country))
                    size = reader.setTexts(reply, job->m_country);
                reply->m_isFound = 1;
            }
        }
        sendMessage(m_request, size);
    }
    return reply != 0;
}

int CLwtPoiDetailResult::handleResult(const CLwtPoiResultHandle &handle)
{
    if (m_jobAmount) {
        SLwtPoiDetailJob *job = m_details;
        for (unsigned short i = 0; i < JobAmount; i++, job++) {
            if (job->m_isUsed) {
                switch (handle.getState()) {
                case CLwtPoiResultHandle::StateFailed:
                    sendDetails(1, 0, job);
                    break;
                case CLwtPoiResultHandle::StateCancelled:
                    sendDetails(2, 0, job);
                    break;
                case CLwtPoiResultHandle::StateSearching:
                case CLwtPoiResultHandle::StateFinished: {
                    CLwtPoiResultEntry *entry = findEntry(job->m_name, handle.getList(), handle.getAmount());
                    if (!entry && handle.getState() == CLwtPoiResultHandle::StateSearching)
                        break;
                    if (sendDetails(!entry || !m_builder.buildPoiDetails(entry, job->m_country) ? 1 : 0, entry, job))
                        removeJob(job);
                    break;
                }
                }
            }
        }
    }
    return 0;
}
