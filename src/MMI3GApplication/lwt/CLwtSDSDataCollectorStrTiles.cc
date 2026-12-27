/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN20ILwtSDSDataCollectorC2Ev=0x08f2070c _ZTV28CLwtSDSDataCollectorStrTiles=0x09921a64 _ZN28CLwtSDSDataCollectorStrTilesC1ERK12SLwtPositionPKcii=0x08f20be0 _ZN13CLwtSDSFileIOC1Ev=0x08f238a4 _ZN19CLwtSDSOptionStringC1EPKccci=0x08f204fc _ZN19CLwtSDSOptionStringD1Ev=0x08f2056c __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c memset=0x0804b7cc strlen=0x0804cc08 */
#include "CLwtSDSDataCollectorStrTiles.h"
#include "CLwtSDSOptionString.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);
int isRegularFile(const char *path) __asm__("FUN_08f204bc");

extern const char tileDirectory[] __asm__("s_09921a80");
extern const char tileSeparator[] __asm__("s_09921a8c");
extern const char tileNumberSeparator[] __asm__("s_09921a90");
extern const char tileLanguage[] __asm__("s_09921a94");
extern const char phonemeTile[] __asm__("s_09921a9c");
extern const char orthographicTile[] __asm__("s_09921aa4");
extern const char tileNameFormat[] __asm__("s_09921aac");
extern const char tileNotFound[] __asm__("s_09921ab0");
extern const char typeNotSupported[] __asm__("s_09921b00");
extern const char tileIndexName[] __asm__("s_09921c38");
extern const char tileAdded[] __asm__("s_09921c44");
extern int tileTrace __asm__("d_09d5e734");
extern const char tileHeader[] __asm__("s_09921b60");
extern const char tileMagic[] __asm__("s_09921ba8");
extern const char tileSize[] __asm__("s_09921bc8");
extern const char tileMatrix[] __asm__("s_09921be4");
extern const char tileOffset[] __asm__("s_09921c1c");

CLwtSDSDataCollectorStrTiles::CLwtSDSDataCollectorStrTiles(const SLwtPosition &position, const char *language, int radius, int maximumSize)
    : m_index(0), m_language(language), m_name(), m_position(position), m_radius(radius ? radius : DefaultRadius), m_tileExtent(0),
      m_maximumSize(maximumSize ? maximumSize : DefaultSize), m_distance(0), m_size(0), m_header(), m_column(0), m_row(0), m_firstRing(0),
      m_ring(0), m_direction(0), m_x(0), m_y(0), m_spiral()
{
    *m_name = 0;
    if (!(m_position.m_x || m_position.m_y)) {
        int segment;
        readCurrentPosition(&segment, &m_position, 0, LwtPositionTimeout);
    }
    m_header.m_magic = 0;
}

int CLwtSDSDataCollectorStrTiles::isAvailable()
{
    int isAvailable = 0;
    if (moveToFirst()) {
        isAvailable = 1;
        m_file.closeFile();
    }
    return isAvailable;
}

int CLwtSDSDataCollectorStrTiles::getTotalSize()
{
    int size = 0;
    if (moveToFirst()) {
        while (moveToNext())
            ;
        size = m_size;
    }
    return size;
}

int CLwtSDSDataCollectorStrTiles::createSCLFileName(char *name, unsigned size, int isPhoneme)
{
    int length = 0;
    if (name) {
        CLwtSDSOptionString path(m_file.getDirectory(), 1, 1, length);
        path.append(tileDirectory);
        path.append(m_language);
        path.append(tileSeparator);
        path.append(m_x + m_column + m_header.m_firstColumn);
        path.append(tileSeparator);
        path.append(m_x + m_column + m_header.m_firstColumn);
        path.append(tileNumberSeparator);
        path.append(m_y + m_row + m_header.m_firstRow);
        if (isPhoneme) {
            path.append(tileLanguage);
            path.append(m_language);
            path.append(phonemeTile);
        } else {
            path.append(orthographicTile);
        }
        if (strlen(path.getText()) < size) {
            length = navPrint(name, size, tileNameFormat, path.getText());
            name[length] = 0;
        } else {
            *name = 0;
        }
        if (!isRegularFile(name)) {
            lwtTrace(lwtTraceInfo, tileNotFound, name);
            length = 0;
            *name = 0;
        }
    }
    return length;
}

int CLwtSDSDataCollectorStrTiles::getData(int type, char *buffer, int size)
{
    int length = -1;
    if (buffer) {
        *buffer = 0;
        switch (type) {
        case CLwtSDSDataCollectorBase::ColumnOrthographicTile:
            length = createSCLFileName(buffer, size, 0);
            break;
        case CLwtSDSDataCollectorBase::ColumnPhonemeTile:
            length = createSCLFileName(buffer, size, 1);
            break;
        default:
            lwtTrace(lwtTraceInfo, typeNotSupported, type);
            break;
        }
    }
    return length;
}

int CLwtSDSDataCollectorStrTiles::readTileHeaderFromBinary()
{
    unsigned isRead = m_file.read((char *)&m_header, sizeof m_header);
    if (isRead) {
        SLwtPosition from;
        SLwtPosition to;
        from.m_x = m_header.m_firstColumn * m_header.m_tileWidth;
        to.m_x = from.m_x;
        from.m_y = m_header.m_firstRow * m_header.m_tileHeight;
        to.m_y = (m_header.m_firstRow + 1) * m_header.m_tileHeight;
        int width = getWidth(&to, &from) / 10;
        int height = getHeight(&to, &from) / 10;
        m_tileExtent = height > width ? height : width;
        lwtTrace(&tileTrace, tileHeader);
        lwtTrace(&tileTrace, tileMagic, m_header.m_magic, m_header.m_format);
        lwtTrace(&tileTrace, tileSize, m_header.m_tileWidth, m_header.m_tileHeight);
        lwtTrace(&tileTrace, tileMatrix, m_header.m_firstColumn, m_header.m_columnAmount, m_header.m_firstRow, m_header.m_rowAmount);
        lwtTrace(&tileTrace, tileOffset, m_header.m_offset, m_header.m_criteria);
    }
    return isRead;
}

int CLwtSDSDataCollectorStrTiles::openTileIndex()
{
    int isOpen = 0;
    CLwtSDSOptionString path(tileDirectory, 1, 1, 0);
    path.append(m_language);
    path.append(tileSeparator);
    isOpen = m_file.openFileForRead(tileIndexName, path.getText());
    if (isOpen)
        isOpen = readTileHeaderFromBinary();
    if (!isOpen)
        m_file.closeFile();
    return isOpen;
}

int CLwtSDSDataCollectorStrTiles::moveToFirst()
{
    int isFound = 0;
    if ((m_position.m_x || m_position.m_y) && openTileIndex()) {
        if (m_header.m_magic == SLwtTileHeader::Magic) {
            m_column = m_position.m_x / m_header.m_tileWidth - m_header.m_firstColumn - 1;
            m_row = m_position.m_y / m_header.m_tileHeight - m_header.m_firstRow;
            if (m_column >= 0 && (unsigned)m_column < (unsigned)m_header.m_columnAmount && m_row >= 0 && (unsigned)m_row < (unsigned)m_header.m_rowAmount) {
                m_firstRing = 0;
                m_ring = 0;
                m_x = 0;
                m_y = 0;
                m_direction = 0;
                m_spiral.m_isTurning = 0;
                m_spiral.m_corner = 0;
                m_spiral.m_step = 0;
                int extent = m_header.m_tileHeight;
                if (extent > m_header.m_tileWidth)
                    extent = m_header.m_tileWidth;
                m_distance = extent / 2;
                isFound = 1;
                m_size = readTileSize(m_column, m_row);
            } else {
                m_radius = 0;
                m_maximumSize = 0;
            }
        }
        if (!isFound)
            m_file.closeFile();
    }
    return isFound;
}

int CLwtSDSDataCollectorStrTiles::moveToNextTile()
{
    int x = m_x;
    switch (m_direction) {
    case 0:
        turn();
        m_x = m_spiral.m_x;
        m_y = m_spiral.m_y;
        break;
    case 1:
        m_x = m_y;
        m_y = -x;
        break;
    case 2:
        m_x = m_y;
        m_y = -x;
        break;
    case 3:
        m_x = m_y;
        m_y = -x;
        break;
    }
    int size = readTileSize(m_x + m_column, m_y + m_row);
    if (size) {
        m_size += size;
        m_distance = m_ring * m_tileExtent;
        lwtTrace(lwtTraceInfo, tileAdded, m_x, m_y, m_direction, m_size);
    }
    m_direction = (m_direction + 1) & 3;
    return size;
}

int CLwtSDSDataCollectorStrTiles::moveToNext()
{
    int hasNext = 0;
    if (m_index < (unsigned)(m_header.m_columnAmount * m_header.m_rowAmount) && (m_size < m_maximumSize || m_distance < m_radius)) {
        for (;;) {
            if (!moveToNextTile())
                continue;
            int column = m_x + m_column;
            if (column < 0 || (unsigned)column >= (unsigned)m_header.m_columnAmount)
                continue;
            int row = m_y + m_row;
            if (row < 0 || (unsigned)row >= (unsigned)m_header.m_rowAmount)
                continue;
            break;
        }
        m_index++;
        if (m_index < (unsigned)(m_header.m_columnAmount * m_header.m_rowAmount) && m_size < m_maximumSize && m_distance < m_radius)
            hasNext = 1;
        else
            hasNext = 0;
    }
    if (!hasNext) {
        m_file.closeFile();
        m_spiral.m_y = 0;
        m_spiral.m_x = 0;
        m_spiral.m_step = 0;
        m_spiral.m_corner = 0;
        m_spiral.m_isTurning = 0;
    }
    return hasNext;
}

unsigned CLwtSDSDataCollectorStrTiles::getEstimatedSize() const
{
    unsigned size = (m_ring + 2) * m_tileExtent;
    return size * 3 / 2;
}
