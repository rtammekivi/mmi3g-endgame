/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBDmsSqlServiceImpl.h"

extern const char createTableCommand[] __asm__("s_09486ef8");
extern const char createViewCommand[] __asm__("s_09486f08");
void toUpperCase(CHBString &text) __asm__("FUN_08c79a20");

inline int isWordLetter(char letter)
{
    return (letter != ' ') & (letter != '(');
}

CHBString CHBDmsSqlServiceImpl::nextWord(const CHBString &text, int &position) const
{
    CHBString word;
    const char *data = text.c_str();
    char letter[2];
    letter[0] = data[position++];
    letter[1] = 0;
    while (letter[0] == ' ' && (unsigned)position <= (unsigned)text.length())
        letter[0] = data[position++];
    while (isWordLetter(letter[0]) && letter[0] && (unsigned)position <= (unsigned)text.length()) {
        word += letter;
        letter[0] = data[position++];
    }
    return word;
}

int CHBDmsSqlServiceImpl::isCommand(const CHBString &query, const CHBString &command, int &position)
{
    position = 0;
    CHBString commandVerb = nextWord(command, position);
    CHBString commandObject = nextWord(command, position);
    position = 0;
    CHBString verb = nextWord(query, position);
    CHBString object = nextWord(query, position);
    int isEqual = 0;
    toUpperCase(commandVerb);
    toUpperCase(commandObject);
    toUpperCase(verb);
    toUpperCase(object);
    if (verb == commandVerb && object == commandObject)
        isEqual = 1;
    return isEqual;
}

int CHBDmsSqlServiceImpl::createTable(const CHBString &query, CHBString &name)
{
    int result = -1;
    int position = 0;
    int isCreate = isCommand(query, CHBString(createTableCommand), position);
    if (!isCreate) {
        position = 0;
        isCreate = isCommand(query, CHBString(createViewCommand), position);
    }
    if (isCreate) {
        name = nextWord(query, position);
        result = 0;
    }
    return result;
}
