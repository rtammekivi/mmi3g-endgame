/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: fgetc=0x0804bf04 feof=0x08049be8 */

struct FILE;

extern "C" {
int fgetc(FILE *file);
int feof(FILE *file);
}

class CAbbreviationList {
public:
    int readLine(FILE *file, char *text, int size) const __asm__("FUN_09384928");
};

int CAbbreviationList::readLine(FILE *file, char *text, int size) const
{
    int isRead = 0;
    char character = 0;
    int isUsable = text && file;
    if (isUsable) {
        *text = 0;
        while ((!feof(file) && (character = fgetc(file)) == '#') || character == '\n') {
            while (!feof(file) && character != '\n')
                character = fgetc(file);
            character = fgetc(file);
        }
        char *position = text;
        if (!feof(file) && size) {
            do {
                *position++ = character;
                if (--size == 0 || feof(file))
                    break;
                character = fgetc(file);
            } while (character != '\n');
        }
        if (*text) {
            *position = 0;
            isRead = 1;
        }
    }
    return isRead;
}
