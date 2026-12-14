static void store_stack_byte(char *address)
{
    *address = 'Y';
}

static int check_stack_write(void)
{
    char buf[1020];
    char *address = &buf[1018];

    buf[1017] = 'A';
    buf[1018] = 'B';
    buf[1019] = 'C';
    *address = 'Z';
    if (buf[1018] != 'Z') return 18;
    if (buf[1017] != 'A' || buf[1019] != 'C') return 19;

    store_stack_byte(&buf[1018]);
    if (buf[1018] != 'Y') return 20;
    if (buf[1017] != 'A' || buf[1019] != 'C') return 21;
    return 0;
}

int main(void)
{
    static const unsigned offsets[] = {
        254, 255, 256, 509, 510, 511,
        764, 765, 766, 1016, 1017, 1018,
        1019, 1023, 1024, 2047, 2048
    };
    char buf[2049];
    unsigned i;

    for (i = 0; i < sizeof(offsets) / sizeof(offsets[0]); ++i)
        buf[offsets[i]] = i + 1;

    if (buf[254] != 1) return 1;
    if (buf[255] != 2) return 2;
    if (buf[256] != 3) return 3;
    if (buf[509] != 4) return 4;
    if (buf[510] != 5) return 5;
    if (buf[511] != 6) return 6;
    if (buf[764] != 7) return 7;
    if (buf[765] != 8) return 8;
    if (buf[766] != 9) return 9;
    if (buf[1016] != 10) return 10;
    if (buf[1017] != 11) return 11;
    if (buf[1018] != 12) return 12;
    if (buf[1019] != 13) return 13;
    if (buf[1023] != 14) return 14;
    if (buf[1024] != 15) return 15;
    if (buf[2047] != 16) return 16;
    if (buf[2048] != 17) return 17;
    return check_stack_write();
}
