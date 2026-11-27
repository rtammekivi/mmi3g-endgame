extern char wav_parser_interfaces[];

int AoAddStatic(void *interfaces);

int wav_parser_init(void)
{
    AoAddStatic(wav_parser_interfaces);
    return 1;
}
