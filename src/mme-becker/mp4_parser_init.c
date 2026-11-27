extern char mp4_parser_interfaces[];

int AoAddStatic(void *interfaces);

int mp4_parser_init(void)
{
    AoAddStatic(mp4_parser_interfaces);
    return 1;
}
