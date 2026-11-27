extern char wma9_parser_interfaces[];

int AoAddStatic(void *interfaces);

int wma9_parser_init(void)
{
    AoAddStatic(wma9_parser_interfaces);
    return 1;
}
