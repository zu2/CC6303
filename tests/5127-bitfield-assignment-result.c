struct Bits { unsigned int low:2, value:3, high:3; } bits;
struct Word { unsigned int value:16; } word;
struct Plain { int value:1; } plain;

static unsigned int put(struct Bits *p, unsigned int value)
{
    return (p->value = value);
}

static unsigned int zero(struct Bits *p)
{
    return (p->value = 0);
}

unsigned int values[] = {0,1,7,8,0xff,0x100,0xffff};

int main(void)
{
    struct Bits local;
    unsigned int i;
    bits.low = 3;
    bits.high = 5;
    local.low = 2;
    local.high = 6;
    if ((bits.value = 0) != 0) return 1;
    if ((bits.value = 7) != 7) return 2;
    if (zero(&bits) != 0) return 3;
    for (i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        if (put(&bits, values[i]) != (values[i] & 7)) return 4;
        if (bits.value != (values[i] & 7) || bits.low != 3 || bits.high != 5) return 5;
        if (put(&local, values[i]) != (values[i] & 7)) return 6;
        if (local.value != (values[i] & 7) || local.low != 2 || local.high != 6) return 7;
    }
    if ((bits.low = 0) != 0 || (bits.high = 7) != 7) return 8;
    if ((word.value = 0x1234) != 0x1234 || word.value != 0x1234) return 9;
    if ((plain.value = 1) != 1 || plain.value != 1) return 10;
    return 0;
}
