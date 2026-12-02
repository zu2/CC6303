struct Bits { unsigned int low:3, value:3, high:2; } bits;
struct Signed { signed int value:1; } sign;

static void set(unsigned int n)
{
    bits.value = n;
}

static unsigned int used(unsigned int n)
{
    return (bits.value = n);
}

static void set_signed(int n)
{
    sign.value = n;
}

int main(void)
{
    unsigned int i;
    bits.low = 5;
    bits.high = 2;
    for (i = 0; i < 10; ++i) {
        set(i);
        if (bits.value != (i & 7)) return 1;
        if (used(i) != (i & 7)) return 2;
        if (bits.low != 5 || bits.high != 2) return 3;
    }
    set_signed(-1);
    if (sign.value != -1) return 4;
    (void)(bits.value = 1);
    if (bits.value != 1) return 5;
    bits.value = 3, bits.value = 4;
    if (bits.value != 4) return 6;
    if ((bits.value = 0) || !(bits.value = 1)) return 7;
    if (bits.value != 1 || bits.low != 5 || bits.high != 2) return 8;
    return 0;
}
