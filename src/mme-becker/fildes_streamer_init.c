extern char fildes_streamer_interfaces[];

int AoAddStatic(void *interfaces);

int fildes_streamer_init(void)
{
    AoAddStatic(fildes_streamer_interfaces);
    return 1;
}
