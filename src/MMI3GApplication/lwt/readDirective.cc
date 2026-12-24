/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: feof=0x08049be8 fgetc=0x0804bf04 */
struct FILE;

extern "C" {
int feof(FILE *file);
int fgetc(FILE *file);
}

class CAbbreviationFileReader {
public:
    int readDirective(FILE *file, char *text, int size) __asm__("FUN_09384cb0");
};

int CAbbreviationFileReader::readDirective(FILE *file, char *text, int size)
{
    int isFound = 0;
    int isUsable = text && file;
    if (isUsable) {
        *text = 0;
        while (!isFound && !feof(file) && (char)fgetc(file) == '#') {
            char character = fgetc(file);
            if (character == '!') {
                while (size && !feof(file) && (character = fgetc(file)) != '\n') {
                    *text = character;
                    size--;
                    text++;
                }
                *text = 0;
                isFound = 1;
            } else {
                while (character != '\n') {
                    if (feof(file))
                        break;
                    character = fgetc(file);
                }
            }
        }
    }
    return isFound;
}
