/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strlen=0x0804cc08 */

int strlen(const char *text);

int xacCountryFromAlpha2(char *code, const char *name) __asm__("FUN_08281cd4");
int xacCountryFromAlpha3(char *code, const char *name) __asm__("FUN_08281c20");
int xacCountryNumber(char *code, int *number) __asm__("FUN_082814c8");
int xacCountryOf(const char *name) __asm__("FUN_0827cde4");

int xacCountryOf(const char *name)
{
    char code[4];
    int number;
    int result = 0;

    if (name) {
        number = result;
        switch (strlen(name)) {
        case 2:
            xacCountryFromAlpha2(code, name);
            break;
        case 3:
            xacCountryFromAlpha3(code, name);
            break;
        default:
            return 0;
        }
        xacCountryNumber(code, &number);
        result = number;
    }
    return result;
}
