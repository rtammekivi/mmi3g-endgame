/* cflags: -gcc=3.4 -Os -fno-optimize-sibling-calls -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef int (*FAddBlocks)(void *blocks, int count);

int addNameBlock(void *blocks, FAddBlocks add) __asm__("FUN_08f09440");
int addVectorBlocks(void *blocks, FAddBlocks add) __asm__("FUN_08f0945e");
int xacAddNameBlocks(void *blocks, int count) __asm__("FUN_0827d880");
int xacAddVectorBlocks(void *blocks, int count) __asm__("FUN_0827d7b4");

void addTextBlocks(char *text) __asm__("FUN_08f0947c");

void addTextBlocks(char *text)
{
    addNameBlock(text + 0x5cec, xacAddNameBlocks);
    addVectorBlocks(text + 0x6e78, xacAddVectorBlocks);
}
