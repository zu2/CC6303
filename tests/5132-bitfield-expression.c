struct Bits { unsigned int low:3; signed int value:9; unsigned int high:4; } bits;
struct Count { unsigned int value:3; } count;
unsigned int calls;

static struct Bits *target(void)
{
    ++calls;
    return &bits;
}

static long widen(long n)
{
    return n;
}

static int update(struct Bits *p, unsigned int op)
{
    switch (op) {
        case 0: return p->value /= count.value;
        case 1: return p->value %= count.value;
        case 2: return p->value *= count.value;
        case 3: return p->value >>= count.value;
        default: return p->value += count.value;
    }
}

int main(void)
{
    struct Bits local;
    bits.low = 5;
    bits.high = 9;
    count.value = 2;
    bits.value = -7;
    if (update(&bits, 0) != -3 || bits.value != -3) return 1;
    bits.value = -7;
    if (update(&bits, 1) != -1 || bits.value != -1) return 2;
    bits.value = -7;
    if (update(&bits, 2) != -14 || bits.value != -14) return 3;
    bits.value = -8;
    if (update(&bits, 3) != -2 || bits.value != -2) return 4;
    bits.value = -7;
    if (update(&bits, 4) != -5 || bits.value != -5) return 5;
    if (bits.low != 5 || bits.high != 9) return 6;
    if (widen(bits.value) != -5L || (long)bits.value != -5L) return 7;
    if ((unsigned long)bits.value != (unsigned long)-5L) return 8;
    if (widen(count.value) != 2L || (long)count.value != 2L) return 9;
    if ((count.value ? bits.value : count.value) != -5) return 10;
    if ((count.value ? count.value : bits.value) != 2) return 11;
    local.low = 6;
    local.high = 10;
    if ((local.value = -7) != -7 || local.value++ != -7) return 12;
    if (--local.value != -7 || local.low != 6 || local.high != 10) return 13;
    if ((target()->value = -7) != -7 || calls != 1) return 14;
    if (target()->value++ != -7 || calls != 2) return 15;
    if (--target()->value != -7 || calls != 3) return 16;
    return 0;
}
