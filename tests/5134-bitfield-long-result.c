struct Bits { unsigned int value:3; signed int negative:3; } bits;
long large = 65536L;

int main(void)
{
    bits.value = 1;
    bits.negative = -1;
    if (bits.value + 65536L != 65537L) return 1;
    if (65536L + bits.value != 65537L) return 2;
    if (bits.value + large != 65537L) return 3;
    if ((bits.value | 0x10000UL) != 0x10001UL) return 4;
    if (bits.value * large != 65536L) return 5;
    if (bits.negative + large != 65535L) return 6;
    if ((bits.value = 1) + large != 65537L) return 7;
    if (bits.value++ + large != 65537L) return 8;
    if (++bits.value + large != 65539L) return 9;
    if ((bits.value ? bits.value : 0) + large != 65539L) return 10;
    return 0;
}
