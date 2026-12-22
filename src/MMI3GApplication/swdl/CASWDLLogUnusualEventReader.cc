/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN18CSWUnusualEventPtrD1Ev=0x086881dc _ZN18CSWUnusualEventPtrC1EP15CSWUnusualEvent=0x086878f4 _ZN15CSWUnusualEventC1Ev=0x086a908c */
#include "CASWDLLogUnusualEventReader.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

void CASWDLLogUnusualEventWriter::write()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    const CSWUnusualEventList &events = container->CASWDLLoggingDataContainer::events();
    if (events.count() > 0) {
        CSWFileWriter writer;
        bool failed = !writer.open(container->blockUnusualFile(), 0) || !writer.write((unsigned char)0);
        if (!failed) {
            for (int i = 0; i < events.count(); i++) {
                const CSWUnusualEventPtr &event = events.at(i);
                if (event.isValid() && !event->write(writer))
                    break;
            }
        }
    }
}

int CASWDLLogUnusualEventReader::code(int index) const
{
    if (index >= m_events.count() || !m_events.at(index).isValid())
        return 0;
    return m_events.at(index)->m_code;
}

const CSWString &CASWDLLogUnusualEventReader::version(int index) const
{
    if (index >= m_events.count() || !m_events.at(index).isValid())
        return m_unknown;
    return m_events.at(index)->m_version;
}

const CSWString &CASWDLLogUnusualEventReader::device(int index) const
{
    if (index >= m_events.count() || !m_events.at(index).isValid())
        return m_unknown;
    return m_events.at(index)->m_device;
}

const CSWString &CASWDLLogUnusualEventReader::name(int index) const
{
    if (index >= m_events.count() || !m_events.at(index).isValid())
        return m_unknown;
    return m_events.at(index)->name();
}

void CASWDLLogUnusualEventReader::read()
{
    m_events.removeAll();
    m_events.shrink();
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileReader reader;
    if (reader.open(container->unusualFile(), 0, true)) {
        unsigned char version = 0;
        if (!reader.read(version))
            return;
        if (version == 0) {
            while (!reader.isEnd()) {
                CSWUnusualEventPtr event(new CSWUnusualEvent);
                if (!event->read(reader))
                    break;
                m_events.append(event);
            }
        }
    }
}
