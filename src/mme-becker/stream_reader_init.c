extern char stream_reader_interfaces[];

int AoAddStatic(void *interfaces);

int stream_reader_init(void)
{
    AoAddStatic(stream_reader_interfaces);
    return 1;
}
