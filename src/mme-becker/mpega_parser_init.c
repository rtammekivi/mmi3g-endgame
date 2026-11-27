extern char mpega_parser_interfaces[];

int AoAddStatic(void *interfaces);

int mpega_parser_init(void)
{
    AoAddStatic(mpega_parser_interfaces);
    return 1;
}
