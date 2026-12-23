/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: sprintf=0x0804bf58 sscanf=0x0804b4d8 strncpy=0x0804b1ac memcpy=0x08049910 */
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
int sscanf(const char *text, const char *format, ...);
char *strncpy(char *target, const char *source, unsigned size);
}

extern const char s_number[] __asm__("s_0991d698");
extern const char s_wrongDescription[] __asm__("s_0991d6ac");
extern const char s_noCategory[] __asm__("s_0991d6ec");
extern const char s_unknownState[] __asm__("s_0991d738");
extern const char s_filterValue[] __asm__("s_0991d77c");

struct SChildKinds {
    int m_kinds[4];
};

extern const SChildKinds childKinds __asm__("d_0991d69c");

int isLitSearchAttribute(unsigned type) __asm__("FUN_08cd05ec");
int toCategory(int kind, int value) __asm__("FUN_08efd464");
int guidanceLanguage() __asm__("FUN_08edb268");
SNavDataQueue *poiQueue() __asm__("FUN_08efcf20");
int findPoi(SNavDataQueue *queue, const CLimFilter *filter) __asm__("FUN_08efd000");

static inline int isNameCharacter(int character)
{
    return character && character != '\t';
}

void SLimJob::reset(int hasData)
{
    m_state = 0;
    m_level = 0;
    m_isExact = 0;
    m_hasName = 0;
    m_isNear = 0;
    m_type = 0;
    m_childState = 0;
    m_isContinued = 0;
    m_lastColumn = 0;
    m_kind = 36;
    m_isSorted = 0;
    m_isTyped = 0;
    m_order = 0;
    m_filterValue = 0;
    if (hasData) {
        m_data->m_flags = 0;
        m_data->m_nameFlags = 0;
        m_data->m_town[0] = 0;
        m_data->m_options.m_0 = 0;
        m_data->m_options.m_4 = 0;
        m_data->m_options.m_code[0] = 0;
        m_data->m_options.m_code[0] = 0;
        m_data->m_options.m_codeKind = 0;
    }
    m_message = 0;
}

int SLimJob::getColumn(const CISLitColumns *columns, const char *text, int kind, int lastKind)
{
    int column = 36;
    switch (kind) {
    case 271:
        column = 0;
        break;
    case 1:
        column = 1;
        break;
    case 3:
        column = 24;
        break;
    case 517:
        column = 4;
        break;
    case 16:
        column = 6;
        break;
    case 257:
        column = 10;
        break;
    case 1280:
        column = 19;
        break;
    case 5:
        column = columns->m_columns[30].m_text[0] ? 33 : 27;
        break;
    case 2:
        column = 30;
        if (m_filter.isForward() && (!columns->m_columns[24].m_text[0] || !columns->m_columns[2].m_text[0]))
            column = 3;
        break;
    case 6:
        column = m_filter.isStart() && !m_filter.isForward() ? 29 : 2;
        break;
    case 4:
        column = columns->m_columns[30].m_text[0] ? 32 : 26;
        break;
    case 127:
        if (m_filter.has(517)) {
            if (lastKind == 517)
                column = 5;
        } else if (m_filter.isStart()) {
            column = 31;
            if (m_filter.isForward()) {
                column = 5;
                if (lastKind) {
                    switch (lastKind) {
                    case 3:
                        column = 25;
                        break;
                    case 4:
                    case 5:
                        column = 28;
                        break;
                    }
                }
            }
        }
        break;
    case 513:
        copyLitText(m_data->m_town, text, sizeof(m_data->m_town));
        column = 34;
        break;
    case 8:
        column = 8;
        break;
    case 121:
    case 123:
    case 124:
    case 267:
    case 280:
    case 283:
    case 383:
    case 385:
    case 515:
    case 518:
    case 519:
    case 523:
    case 20480:
        column = 34;
        break;
    default:
        column = 21;
        if (!m_filter.isCategory(kind))
            column = 36;
        break;
    }
    if ((column > 5 && column != 34) != 0 && m_filter.has(517))
        column = 36;
    return column;
}

int SLimJob::readFilter(int isEmptyAllowed)
{
    char text[120];
    int kind;
    int hasCategory = 0;
    int isWrong = 0;
    int category = 0;
    int lastKind = 0;
    CISLitColumns *columns = m_data->getColumns();
    columns->reset();
    columns->m_type = 34;
    CLimFilter *filter = &m_filter;
    filter->rewind();
    while (!isWrong && filter->next(&kind, text, sizeof(text))) {
        int column = getColumn(columns, text, kind, lastKind);
        if (column != 36) {
            if (column == 21) {
                if (hasCategory) {
                    if (columns->m_columns[21].m_text[0]) {
                        column = 23;
                        sprintf(columns->m_columns[22].m_text, s_number, filter->getCategory(kind));
                    } else {
                        sprintf(columns->m_columns[20].m_text, s_number, toCategory(category, kind));
                    }
                } else {
                    category = kind;
                    sprintf(columns->m_columns[19].m_text, s_number, filter->getCategory(category));
                    hasCategory = 1;
                }
            } else if (column == 19) {
                if (hasCategory)
                    continue;
            }
            if (column != 34) {
                copyLitText(columns->m_columns[column].m_text, text, sizeof(columns->m_columns[column].m_text));
                columns->m_type = column;
            }
        } else if ((kind == 262 || kind == 263 || kind == 279) != 0) {
            if (text[0]) {
                copyLitText(m_data->m_options.m_code, text, sizeof(m_data->m_options.m_code));
                switch (kind) {
                case 263:
                    m_data->m_options.m_codeKind = 1;
                    break;
                case 262:
                    m_data->m_options.m_codeKind = 2;
                    break;
                case 279:
                    m_data->m_options.m_codeKind = 3;
                    break;
                default:
                    m_data->m_options.m_codeKind = 0;
                    m_data->m_options.m_code[0] = 0;
                    break;
                }
                columns->m_type = 34;
            }
        } else {
            columns->m_type = 36;
            isWrong = 1;
            break;
        }
        lastKind = kind;
    }
    if (filter->has(383)
        && (columns->m_type == 30 || (columns->m_type == 24 && !columns->m_columns[3].m_text[0]))) {
        columns->m_type = 35;
        filter->getPosition(&m_data->m_x, &m_data->m_y, 383, 0);
        if (columns->m_columns[24].m_text[0]) {
            m_isContinued = 1;
            filter->setState(4);
        }
    }
    int result = 0;
    if (!isWrong) {
        switch (columns->m_type) {
        case 34:
            if (!isEmptyAllowed)
                break;
        default:
            result = 1;
            break;
        }
    }
    return result;
}

int SLimJob::readChild(CISLitColumns *columns)
{
    int result = 0;
    short count = 0;
    char texts[4][120];
    int kind = 0;
    SChildKinds order = childKinds;
    while (count < sizeof(order.m_kinds) / sizeof(order.m_kinds[0]) && m_filter.next(&kind, texts[count], sizeof(texts[count]))
        && (kind == 4096 || kind == 4097)) {
        if (kind == order.m_kinds[count]) {
            count++;
            m_childState++;
        } else {
            count = -1;
        }
    }
    while (count >= 0 && m_filter.next(&kind, 0, 0)) {
        if (kind == 4096 || kind == 4097) {
            navTrace(&limTrace, 0, s_wrongDescription);
            count = -1;
        }
    }
    if (count >= 0) {
        result = 1;
        m_hasName = 1;
        m_isNear = m_childState == 0 || m_childState == 2;
        m_isExact = m_childState == 1;
        columns->m_columns[columns->m_type].m_text[0] = 0;
        switch (m_childState) {
        case 0:
        case 2:
        case 4:
            break;
        case 1:
            if (texts[0][0]) {
                char *end = texts[0];
                while (isNameCharacter(*end))
                    end++;
                *end = 0;
                copyLitText(columns->m_columns[22].m_text, texts[0], sizeof(columns->m_columns[22].m_text));
            }
            columns->m_type = 22;
            break;
        case 3: {
            const char *end = texts[0];
            while (isNameCharacter(*end))
                end++;
            if (end[0] == '\t' && end[1] == '#') {
                end += 2;
                copyLitText(columns->m_columns[22].m_text, end, sizeof(columns->m_columns[22].m_text));
                copyLitText(columns->m_columns[23].m_text, texts[2], sizeof(columns->m_columns[23].m_text));
                columns->m_type = 23;
            } else {
                navTrace(&limTrace, 0, s_noCategory);
                m_childState = result = 0;
            }
            break;
        }
        default:
            navTrace(&limTrace, 0, s_unknownState, m_childState);
            m_childState = result = 0;
            break;
        }
    }
    return result;
}

int SLimJob::readType(const char **text, int separator)
{
    while (**text && **text != separator)
        ++*text;
    const char *end = *text;
    int type = -1;
    if (end[0] == '\t') {
        if (end[1] == '#' && sscanf(end + 2, s_number, &type) == 1)
            *text += 2;
        else
            type = -1;
    }
    return type;
}

int SLimJob::readList()
{
    CISLitColumns *columns = m_data->getColumns();
    int column = 36;
    char text[120];
    const char *type;
    const char *end;
    unsigned short attribute;
    int isType = 1;
    int wasType = 0;
    int isEmpty = 0;
    int hasChild = 0;
    int isPoi = 0;
    columns->reset();
    m_type = 0;
    attribute = 7;
    int kind = 0;
    CLimFilter *filter = &m_filter;
    filter->rewind();
    while (filter->next(&kind, text, sizeof(text))) {
        int isAttribute = 0;
        switch (kind) {
        case 123:
        case 198:
        case 267:
        case 383:
        case 385:
        case 515:
        case 518:
        case 519:
        case 523:
            continue;
        case 271:
            column = 0;
            break;
        case 1:
            column = 1;
            break;
        case 2:
            column = 3;
            break;
        case 6:
            column = 2;
            break;
        case 127:
            column = 5;
            break;
        case 513:
            if (text[0]) {
                copyLitText(m_data->m_town, text, sizeof(m_data->m_town));
                char *town = m_data->m_town;
                while (*town) {
                    while (isNameCharacter(*town))
                        town++;
                    if (*town == '\t') {
                        if (town[1] == '@')
                            *town = 0;
                        break;
                    }
                }
            }
            continue;
        case 4096:
            column = wasType && (columns, isEmpty) ? 36 : attribute;
            isType = 1;
            isAttribute = 1;
            break;
        case 4097:
            column = wasType && (columns, !isEmpty) ? attribute : 36;
            isType = 0;
            isAttribute = 1;
            if (*text) {
                strncpy(m_data->m_options.m_code, text, 256);
                char *code = m_data->m_options.m_code;
                while (*code) {
                    if (*code == '\t')
                        *code = 0;
                    else
                        code++;
                }
            }
            break;
        default:
            column = 36;
            break;
        }
        if (column == 36)
            break;
        if (isAttribute) {
            if (isType) {
                m_isExact = 0;
                m_isSorted = 0;
                isPoi = 0;
                if (!text[0]) {
                    isEmpty = 1;
                } else {
                    type = text;
                    m_type = readType(&type, '\t');
                    if (m_type >= 0) {
                        char *target = columns->m_columns[column].m_text;
                        copyLitText(target, type, 120);
                        if (m_type == 16) {
                            m_isContinued = 1;
                        } else if (m_type == 4098) {
                            hasChild = 1;
                            break;
                        } else if (m_type == 15) {
                            if (m_isContinued) {
                                if (findPoi(poiQueue(), filter) < 0) {
                                    column = 36;
                                    break;
                                }
                                *target = isPoi;
                                column--;
                                isType = 0;
                                break;
                            }
                            isPoi = 1;
                        }
                        if (m_isTyped && (unsigned)(m_type - 600) < 200)
                            m_isSorted = 1;
                    } else {
                        column = 36;
                        break;
                    }
                }
            } else if (isPoi) {
                end = text;
                while (isNameCharacter(*end))
                    end++;
                if (!*end) {
                    m_isSorted = 1;
                    if (text[0])
                        copyLitText(columns->m_columns[column].m_text, text, 120);
                } else {
                    int number = readType(&end, '\t');
                    if (number >= 0) {
                        copyLitText(columns->m_columns[column].m_text, end, 120);
                        if (number == 1)
                            m_isTyped = number;
                    } else {
                        column = 36;
                        break;
                    }
                }
            } else {
                m_isExact = isLitSearchAttribute(m_type);
                if (m_isExact) {
                    m_hasName = 1;
                    m_level++;
                    switch (m_type) {
                    case 20:
                        m_order = 1;
                        break;
                    case 2:
                        m_order = 2;
                        break;
                    case 3:
                    case 13:
                    case 14:
                    case 17:
                    case 19:
                        m_order = 3;
                        break;
                    default:
                        m_order = 0;
                        break;
                    }
                }
                if (m_type == 16)
                    m_lastColumn = column;
                copyLitText(columns->m_columns[column].m_text, text, 120);
            }
            attribute++;
            wasType = isType;
        } else {
            copyLitText(columns->m_columns[column].m_text, text, 120);
        }
    }
    columns->m_type = column;
    m_isNear = isType;
    if (hasChild)
        return readChild(columns);
    return column != 36;
}

int SLimJob::setFilter(const CLimFilter *filter, int isRead, int isEmptyAllowed)
{
    int result = 1;
    m_filter = *filter;
    if (isRead) {
        reset(1);
        if (filter->isList())
            result = readList();
        else
            result = readFilter(isEmptyAllowed);
        if (result) {
            m_state = 1;
            m_kind = m_data->getColumns()->m_type;
            m_data->getColumns()->m_number = guidanceLanguage();
            if (filter->isList() && filter->has(523) && !filter->findNumber(s_filterValue, &m_filterValue))
                m_filterValue = 0;
        }
    }
    return result;
}

void sortNames(SLimJob *job, int isExact, int isSorted)
{
    CISLitColumns *columns = job->m_data->getColumns();
    for (unsigned short i = 7; i < 17 && i <= (unsigned short)columns->m_type; i += 2) {
        if (isExact || i + 1 != (unsigned short)columns->m_type) {
            int type;
            if (sscanf(columns->m_columns[i].m_text, s_number, &type) != 1)
                type = 0;
            if (isLitSearchAttribute(type) || (unsigned)(type - 600) < 200) {
                const char *text = columns->m_columns[i + 1].m_text;
                while (isNameCharacter(*text))
                    text++;
                if (*text++ == '\t' && *text++ == '#')
                    copyLitText(columns->m_columns[i + 1].m_text, text, 120);
            }
        } else if (isSorted) {
            char *end = columns->m_columns[i + 1].m_text;
            while (isNameCharacter(*end))
                end++;
            *end = 0;
        }
    }
}
