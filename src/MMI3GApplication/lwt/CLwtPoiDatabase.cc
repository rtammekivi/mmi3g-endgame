/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN12CLwtTileAreaC1Ev=0x08301d74 _ZN14CISLitLocationC1Ev=0x0822c3c6 memcpy=0x08049910 */
#include "CLwtPoiDatabase.h"
#include "lwtPosition.h"

struct SLwtTilePosition {
    int m_x;
    int m_y;
    char m_isScaled;
};

int initScale(SLwtTilePosition *position) __asm__("FUN_0827c314");

int getPointDistance(const SLwtTilePosition *first, const SLwtTilePosition *second) __asm__("FUN_0827c6ac");
int getTileWidth(const SLwtTilePosition *first, const SLwtTilePosition *second) __asm__("FUN_0827c670");
int getTileHeight(const SLwtTilePosition *first, const SLwtTilePosition *second) __asm__("FUN_0827c450");

static inline const CLwtTileArea *getTileArea(const CISLitDatabaseIterator *iterator)
{
    return (const CLwtTileArea *)&iterator->m_tileArea;
}

static inline const CLwtTileArea *getPoiArea(const CISLitDatabaseIterator *iterator)
{
    return (const CLwtTileArea *)&iterator->m_poiArea;
}

static inline int isSame(const short &first, const short &second)
{
    short value = first;
    return second == value;
}

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && isSame(first.m_index, second.m_index);
}

int CLwtTileArea::overlaps(const CLwtTileArea &other) const
{
    int isOverlapping = 0;
    if ((m_left <= other.m_left && m_right > other.m_left || other.m_left <= m_left && other.m_right > m_left)
        && (m_bottom <= other.m_bottom && m_top > other.m_bottom || other.m_bottom <= m_bottom && other.m_top > m_bottom))
        isOverlapping = 1;
    return isOverlapping;
}

int CLwtPoiDatabase::getTypes(int maximum, int *types)
{
    if (isNullLocation(&m_root)) {
        if (!m_iterator.seek(0, 0, 0, 0))
            return -1;
        m_root = m_iterator.getCountry();
        if (isNullLocation(&m_root))
            return -1;
    }
    if (!m_iterator.position(&m_root, 0, 0))
        return -1;
    for (int i = 0; i < m_iterator.getPoiAmount() && i < maximum; i++) {
        if (!m_iterator.parseNext(0, 0))
            return -1;
        types[i] = m_iterator.m_elementIndex;
    }
    return m_iterator.getPoiAmount();
}

int CLwtPoiDatabase::openType(int type, int isDetailed)
{
    m_tree.reset();
    m_tileLocation.reset();
    m_level = -1;
    m_isDetailed = isDetailed;
    m_type = type;
    m_x = 0;
    m_y = 0;
    m_tileAmount = 0;
    m_poiAmount = 0;
    if (isNullLocation(&m_root)) {
        if (!m_iterator.seek(0, 0, 0, 0))
            return 0;
        m_root = m_iterator.getCountry();
        if (isNullLocation(&m_root))
            return 0;
    }
    if (!m_iterator.position(&m_root, 0, 0))
        return 0;
    for (int i = 0; i < (int)m_iterator.m_poiAmount; i++) {
        if (!m_iterator.parseNext(0, 0))
            return 0;
        if (m_iterator.m_elementIndex == type) {
            m_tree = m_iterator.getElementStart();
            return 1;
        }
    }
    return 0;
}

void CLwtPoiDatabase::readTile(CLwtPoiTileTarget *target)
{
    int isNested = 0;
    m_tileAmount++;
    int i = 0;
    int amount = m_iterator.m_poiAmount;
    for (; i < amount && target->isActive(); i++) {
        int isParsed = m_iterator.parse();
        if (!isParsed)
            break;
        if (isNested && m_iterator.m_recordType == CISLitIterator::RecordNested)
            isParsed = m_iterator.parse();
        if (!isParsed || m_iterator.m_recordType != CISLitIterator::RecordFirstText)
            break;
        if (m_iterator.m_firstTile == m_type) {
            m_poiAmount++;
            const char *details = 0;
            if (m_isDetailed)
                details = m_iterator.getName();
            if (!target->addPoi(m_iterator.getDisplayText(), details, m_iterator.getTileArea()->m_position.m_x, m_iterator.getTileArea()->m_position.m_y, m_iterator.getFirstTile(),
                                m_iterator.getLastTile(), &m_iterator))
                break;
        }
        isNested = 1;
    }
}

int CLwtPoiDatabase::searchNext(CLwtPoiTileTarget *target)
{
    int side = SideNone;
    int distance = MaximumDistance;
    if (m_covered.m_left > m_bounds.m_left && m_x - m_covered.m_left < distance) {
        distance = m_x - m_covered.m_left;
        side = SideLeft;
    }
    if (m_covered.m_right < m_bounds.m_right && m_covered.m_right - m_x < distance) {
        distance = m_covered.m_right - m_x;
        side = SideRight;
    }
    if (m_covered.m_bottom > m_bounds.m_bottom && m_y - m_covered.m_bottom < distance) {
        distance = m_y - m_covered.m_bottom;
        side = SideBottom;
    }
    if (m_covered.m_top < m_bounds.m_top && m_covered.m_top - m_y < distance)
        side = SideTop;
    switch (side) {
    case SideLeft: {
        int x = m_covered.m_left - 1;
        int y = m_covered.m_bottom;
        int limit = m_bounds.m_left;
        while (y < m_covered.m_top) {
            CLwtTileArea area;
            if (openTile(x, y, 0, &area) && !m_covered.overlaps(area)) {
                readTile(target);
                if (limit < area.m_left)
                    limit = area.m_left;
            }
            y = area.m_top;
        }
        m_covered.m_left = limit;
        break;
    }
    case SideRight: {
        int x = m_covered.m_right;
        int y = m_covered.m_bottom;
        int limit = m_bounds.m_right;
        while (y < m_covered.m_top) {
            CLwtTileArea area;
            if (openTile(x, y, 0, &area) && !m_covered.overlaps(area)) {
                readTile(target);
                if (limit > area.m_right)
                    limit = area.m_right;
            }
            y = area.m_top;
        }
        m_covered.m_right = limit;
        break;
    }
    case SideBottom: {
        int x = m_covered.m_left;
        int y = m_covered.m_bottom - 1;
        int limit = m_bounds.m_bottom;
        while (x < m_covered.m_right) {
            CLwtTileArea area;
            if (openTile(x, y, 0, &area) && !m_covered.overlaps(area)) {
                readTile(target);
                if (limit < area.m_bottom)
                    limit = area.m_bottom;
            }
            x = area.m_right;
        }
        m_covered.m_bottom = limit;
        break;
    }
    case SideTop: {
        int x = m_covered.m_left;
        int y = m_covered.m_top;
        int limit = m_bounds.m_top;
        while (x < m_covered.m_right) {
            CLwtTileArea area;
            if (openTile(x, y, 0, &area) && !m_covered.overlaps(area)) {
                readTile(target);
                if (limit > area.m_top)
                    limit = area.m_top;
            }
            x = area.m_right;
        }
        m_covered.m_top = limit;
        break;
    }
    case SideNone:
        return 0;
    default:
        return 0;
    }
    return 1;
}

int CLwtPoiDatabase::searchFirst(int x, int y, CLwtPoiTileTarget *target)
{
    if (isNullLocation(&m_tree))
        return 0;
    m_bounds.reset();
    m_covered.reset();
    int isFound = openTile(x, y, 1, &m_covered);
    if (isFound) {
        m_x = x;
        m_y = y;
        m_tileAmount = 0;
        m_poiAmount = 0;
        readTile(target);
    }
    return isFound;
}

int CLwtPoiDatabase::getSearchedDistance()
{
    int distance = MaximumDistance;
    SLwtTilePosition position;
    position.m_x = m_x;
    position.m_y = m_y;
    position.m_isScaled = 0;
    initScale(&position);
    if (m_covered.m_left > m_bounds.m_left && m_x >= m_bounds.m_left) {
        SLwtTilePosition edge;
        edge.m_x = m_covered.m_left;
        edge.m_y = m_y;
        edge.m_isScaled = 0;
        initScale(&edge);
        int width = getTileWidth(&position, &edge);
        if (distance > width)
            distance = width;
    }
    if (m_covered.m_right < m_bounds.m_right && m_x <= m_bounds.m_right) {
        SLwtTilePosition edge;
        edge.m_x = m_covered.m_right;
        edge.m_y = m_y;
        edge.m_isScaled = 0;
        initScale(&edge);
        int width = getTileWidth(&edge, &position);
        if (distance > width)
            distance = width;
    }
    if (m_covered.m_bottom > m_bounds.m_bottom && m_y >= m_bounds.m_bottom) {
        SLwtTilePosition edge;
        edge.m_x = m_x;
        edge.m_y = m_covered.m_bottom;
        edge.m_isScaled = 0;
        initScale(&edge);
        int height = getTileHeight(&position, &edge);
        if (distance > height)
            distance = height;
    }
    if (m_covered.m_top < m_bounds.m_top && m_y <= m_bounds.m_top) {
        SLwtTilePosition edge;
        edge.m_x = m_x;
        edge.m_y = m_covered.m_top;
        edge.m_isScaled = 0;
        initScale(&edge);
        int height = getTileHeight(&edge, &position);
        if (distance > height)
            distance = height;
    }
    return distance;
}

int CLwtPoiDatabase::getDistance(int x, int y)
{
    SLwtTilePosition position;
    position.m_x = m_x;
    position.m_y = m_y;
    position.m_isScaled = 0;
    initScale(&position);
    SLwtTilePosition other;
    other.m_x = x;
    other.m_y = y;
    other.m_isScaled = 0;
    initScale(&other);
    return getPointDistance(&position, &other);
}

int CLwtPoiDatabase::isNear(const CLwtTileArea &area, int distance)
{
    if (area.m_left <= m_x && area.m_right > m_x && area.m_bottom <= m_y && area.m_top > m_y)
        return 1;
    if (area.m_right < m_x)
        return getDistance(area.m_right, area.m_bottom) <= distance || getDistance(area.m_right, area.m_top) <= distance;
    if (area.m_left >= m_x)
        return getDistance(area.m_left, area.m_bottom) <= distance || getDistance(area.m_left, area.m_top) <= distance;
    return getDistance(m_x, area.m_bottom) <= distance || getDistance(m_x, area.m_top) <= distance;
}

int CLwtPoiDatabase::searchTree(int depth, int distance, CLwtPoiTileTarget *target)
{
    if (m_iterator.m_recordType == RecordTreeNode) {
        if (depth > MaximumDepth)
            return 0;
        CISLitLocation first;
        CISLitLocation second;
        if (isNear(*getTileArea(&m_iterator), distance))
            first = m_iterator.getTileStart();
        if (isNear(*getPoiArea(&m_iterator), distance))
            second = m_iterator.getTileEnd();
        if (!isNullLocation(&first) && m_iterator.position(&first, 0, 0) && !searchTree(depth + 1, distance, target))
            return 0;
        if (!isNullLocation(&second) && m_iterator.position(&second, 0, 0) && !searchTree(depth + 1, distance, target))
            return 0;
        return 1;
    }
    if (m_iterator.m_recordType == CISLitIterator::RecordPoiTile) {
        readTile(target);
        return 1;
    }
    return 0;
}

void CLwtPoiDatabase::searchNear(int x, int y, int distance, CLwtPoiTileTarget *target)
{
    if (m_iterator.position(&m_tree, 0, 0) && m_iterator.m_recordType == RecordTypeTree) {
        m_level = m_iterator.m_priority;
        if (m_iterator.next()) {
            m_x = x;
            m_y = y;
            searchTree(0, distance, target);
        }
    }
}

int CLwtPoiDatabase::searchNumbers(int depth, int distance, int *const amount, short *numbers, CLwtPoiTileTarget *target)
{
    if (m_iterator.m_recordType == RecordTreeNode) {
        if (depth > MaximumDepth)
            return 0;
        CISLitLocation first;
        CISLitLocation second;
        if (isNear(*getTileArea(&m_iterator), distance))
            first = m_iterator.getTileStart();
        if (isNear(*getPoiArea(&m_iterator), distance))
            second = m_iterator.getTileEnd();
        if (!isNullLocation(&first) && *amount > 0 && m_iterator.position(&first, 0, 0) && !searchNumbers(depth + 1, distance, amount, numbers, target))
            return 0;
        if (!isNullLocation(&second) && *amount > 0 && m_iterator.position(&second, 0, 0) && !searchNumbers(depth + 1, distance, amount, numbers, target))
            return 0;
        return 1;
    }
    if (m_iterator.m_recordType == CISLitIterator::RecordPoiTile) {
        int isNested = 0;
        m_tileAmount++;
        int index = 0;
        int poiAmount = (int)m_iterator.m_poiAmount;
        for (; index < poiAmount && *amount > 0 && target->isActive(); index++) {
            int isParsed = m_iterator.parse();
            if (!isParsed)
                break;
            if (isNested && m_iterator.m_recordType == CISLitIterator::RecordNested)
                isParsed = m_iterator.parse();
            if (!isParsed || m_iterator.m_recordType != CISLitIterator::RecordFirstText)
                break;
            for (int i = 0; i < *amount; i++) {
                if (m_iterator.getFirstTile() == numbers[i]) {
                    int x = m_iterator.getTileArea()->m_position.m_x;
                    int y = m_iterator.getTileArea()->m_position.m_y;
                    if (getDistance(x, y) > distance)
                        break;
                    m_poiAmount++;
                    if (!target->addPoi(m_iterator.getDisplayText(), 0, x, y, m_iterator.getFirstTile(), m_iterator.getLastTile(), &m_iterator))
                        return 0;
                    --*amount;
                    for (; i < *amount; i++)
                        numbers[i] = numbers[i + 1];
                }
            }
            isNested = 1;
        }
        return 1;
    }
    return 0;
}

int CLwtPoiDatabase::searchAllTypes(int x, int y, int distance, CLwtPoiTileTarget *target)
{
    m_tileAmount = 0;
    m_poiAmount = 0;
    m_x = x;
    m_y = y;
    if (isNullLocation(&m_root)) {
        if (!m_iterator.seek(0, 0, 0, 0))
            return 0;
        m_root = m_iterator.getCountry();
        if (isNullLocation(&m_root))
            return 0;
    }
    int result = m_iterator.position(&m_root, 0, 0);
    if (!result)
        return 0;
    int levelAmount = m_iterator.m_priority;
    for (m_level = 0; m_level < levelAmount; m_level++) {
        if (m_level) {
            result = m_iterator.position(&m_root, 0, 0);
            if (!result)
                return 0;
        }
        m_iterator.rewind();
        for (int i = 0; i <= m_iterator.getPoiAmount() + m_level; i++) {
            result = m_iterator.parseNext(0, 0);
            if (!result)
                return 0;
        }
        CISLitLocation tree = m_iterator.getElementStart();
        if (!isNullLocation(&tree)) {
            short numbers[NumberAmount];
            int amount = 0;
            m_iterator.rewind();
            for (int i = 0; i < m_iterator.getPoiAmount() && amount < NumberAmount; i++) {
                result = m_iterator.parseNext(0, 0);
                if (!result)
                    return 0;
                if (isEqual(m_iterator.getElementStart(), tree))
                    numbers[amount++] = m_iterator.getElementIndex();
            }
            result = m_iterator.position(&tree, 0, 0);
            if (!result)
                break;
            m_level = m_iterator.m_priority;
            result = m_iterator.next();
            if (!result)
                break;
            result = searchNumbers(0, distance, &amount, numbers, target);
            if (!result)
                break;
        }
    }
    return result;
}
