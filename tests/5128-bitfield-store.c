struct Small { unsigned int other:1, value:1; } small;
struct Bits { unsigned int low:3, value:9, high:4; unsigned char guard; } bits;

static unsigned int put(struct Bits *p, unsigned int n)
{
    return (p->value = n);
}

int main(void)
{
    unsigned int word = 0x1234;
    unsigned char *bytes = (unsigned char *)&bits;

    small.other = 1;
    if ((small.value = 0) != 0 || small.other != 1) return 1;
    bits.low = 5;
    bits.high = 9;
    bits.guard = 0x5a;
    if (put(&bits, 0xffff) != 0x1ff) return 2;
    if (bits.value != 0x1ff || bits.low != 5 || bits.high != 9) return 3;
    if ((bits.value = 1) != 1) return 4;
    if (bits.low != 5 || bits.high != 9 || bits.guard != 0x5a) return 5;
    /* Bit-fields keep their low-byte-first layout; integers are big endian. */
    if (bytes[0] != 0x0d || bytes[1] != 0x90) return 6;
    bytes = (unsigned char *)&word;
    if (bytes[0] != 0x12 || bytes[1] != 0x34) return 7;
    bits.value = 0x100;
    if (!bits.value) return 8;
    bits.value = 0;
    if (bits.value) return 9;
    return 0;
}
