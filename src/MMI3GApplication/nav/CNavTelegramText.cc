/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strlen */
/* asmtree-syms: strlen=0x0804cc08 */
#pragma interface

extern "C" unsigned strlen(const char *text);

class CNavTelegramText {
public:
    virtual ~CNavTelegramText();
    virtual int encode(char *text, int size) = 0;

};

class CNavTelegramTextWriter {
public:
    int write(CNavTelegramText *telegram, char *text, int size) __asm__("FUN_0938755c");

private:
    enum { HeadSize = 5, MinimumSize = 8, CharacterMask = 63, CharacterBits = 6, FirstCharacter = '0' };
};

unsigned short getTextChecksum(const char *text, int size) __asm__("FUN_09387508");

int CNavTelegramTextWriter::write(CNavTelegramText *telegram, char *text, int size)
{
    int isInvalid = !text || size < MinimumSize;
    if (isInvalid)
        return 0;
    char *body = text + HeadSize;
    if (!telegram->encode(body, size - HeadSize - 1))
        return 0;
    int length = strlen(body);
    unsigned checksum = getTextChecksum(body, length);
    length += HeadSize;
    text[0] = 0xa7;
    text[1] = '\'';
    text[2] = '\t';
    text[3] = (checksum & CharacterMask) + FirstCharacter;
    text[4] = (checksum >> CharacterBits & CharacterMask) + FirstCharacter;
    text[length] = '\n';
    length++;
    text[length] = isInvalid;
    return length;
}
