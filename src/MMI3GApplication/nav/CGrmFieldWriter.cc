/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGrmMostMsg.h"

int writeFieldText(char *data, int size, int *position, const SFieldText *text, int isPlain) __asm__("FUN_08e9da1c");

int CMostMsgStream::writePlainText(SFieldText text)
{
    return writeFieldText(m_buffer->m_data, m_buffer->m_size, &m_position, &text, 1);
}

int CMostMsgStream::writeText(const SFieldText &text)
{
    int result;
    do {
        result = writeFieldText(m_buffer->m_data, m_buffer->m_size, &m_position, &text, 0);
    } while (0);
    return result;
}

int CGrmFieldWriter::writeText(int option, int isPlain, SFieldText text)
{
    if (m_isWritten && isSelected(m_selection, option)) {
        int isDone = 0;
        do {
            if (m_stream->writeOption(option)) {
                if (isPlain) {
                    if (!m_stream->writePlainText(text))
                        break;
                } else {
                    if (!m_stream->writeText(text))
                        break;
                }
                m_count++;
                isDone = 1;
            }
        } while (0);
        if (!isDone)
            m_isWritten = 0;
    }
    return m_isWritten;
}

int CGrmFieldWriter::writeText(int option, const CNavFieldText *text)
{
    if (m_isWritten && isSelected(m_selection, option)) {
        if (m_stream->writeOption(option) && text->pack(m_stream->data(), m_stream->available())) {
            m_stream->advance(text->size());
            m_count++;
        } else {
            m_isWritten = 0;
        }
    }
    return m_isWritten;
}
