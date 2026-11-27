/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SerialPortClose(void **io) __asm__("FUN_08048af0");

void closeNetAccessIO(void **io) __asm__("FUN_081545a0");

void closeNetAccessIO(void **io)
{
    StarRec_PAL_SerialPortClose(io);
}
