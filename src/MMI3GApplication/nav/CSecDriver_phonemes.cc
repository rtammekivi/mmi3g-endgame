/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CSecDriver.h"

extern const char accessState[] __asm__("s_094849c0");

void CSecDriver::loadPhonemeTable()
{
    CPhonemeTable *table = getPhonemeTable();
    secInfo.print(accessState, table->state());
    switch (table->state()) {
    case CPhonemeTable::INITIAL:
    case CPhonemeTable::SEARCHING:
        table->searchFile();
        break;
    case CPhonemeTable::FOUND:
        if (table->allocateEntries(128)) {
            void *buffer = table->entriesBuffer();
            unsigned size = table->entriesSize();
            int isRead = table->load(buffer, size, 0);
            if (isRead) {
                table->setState(CPhonemeTable::HEADER_READ);
            } else {
                table->setState(CPhonemeTable::FAILED);
                m_settings.m_isLoadingFailed = isRead;
            }
        }
        break;
    case CPhonemeTable::HEADER_READ: {
        void *buffer = table->entriesBuffer();
        unsigned size = table->entriesSize();
        table->prepare((const CPhonemeFileHeader *)buffer, size);
        table->releaseEntries();
        table->setState(CPhonemeTable::PREPARED);
        break;
    }
    case CPhonemeTable::PREPARED:
        if (table->allocateText()) {
            void *buffer = table->textBuffer();
            unsigned size = table->textSize();
            int offset = table->textOffset();
            table->load(buffer, size, offset);
        }
        table->setState(CPhonemeTable::TEXT_READ);
        break;
    case CPhonemeTable::TEXT_READ:
        table->setState(CPhonemeTable::TEXT_DONE);
        break;
    case CPhonemeTable::TEXT_DONE:
        if (table->allocateEntries(0)) {
            void *buffer = table->entriesBuffer();
            unsigned size = table->entriesSize();
            int offset = table->entriesOffset();
            table->load(buffer, size, offset);
        }
        table->setState(CPhonemeTable::ENTRIES_READ);
        break;
    case CPhonemeTable::ENTRIES_READ:
        m_settings.m_isLoadingFailed = 0;
        table->setLoaded(1);
        break;
    case CPhonemeTable::NOT_FOUND:
    case CPhonemeTable::FAILED:
        m_settings.m_isLoadingFailed = 0;
        break;
    }
}
