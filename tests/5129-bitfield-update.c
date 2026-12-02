struct Bits { unsigned int before:2, value:3, after:3; unsigned char guard; } bits;
unsigned int calls;

static struct Bits *target(void)
{
    ++calls;
    return &bits;
}

static unsigned int touch(void)
{
    bits.after = 6;
    return 1;
}

static unsigned int update(struct Bits *p, unsigned int n, unsigned int op)
{
    switch (op) {
        case 0: return (p->value += n);
        case 1: return (p->value -= n);
        case 2: return (p->value *= n);
        case 3: return (p->value /= n);
        case 4: return (p->value %= n);
        case 5: return (p->value <<= (n & 1));
        case 6: return (p->value >>= (n & 1));
        case 7: return (p->value &= n);
        case 8: return (p->value |= n);
        case 9: return (p->value ^= n);
        case 10: return ++p->value;
        case 11: return p->value++;
        case 12: return --p->value;
        default: return p->value--;
    }
}

unsigned char result[] = {5,7,6,0,2,4,1,2,3,1,3,2,1,2};
unsigned char stored[] = {5,7,6,0,2,4,1,2,3,1,3,3,1,1};

int main(void)
{
    unsigned int i;
    bits.before = 3;
    bits.after = 5;
    bits.guard = 0x5a;
    for (i = 0; i < sizeof(result); ++i) {
        bits.value = 2;
        if (update(&bits, 3, i) != result[i]) return 1;
        if (bits.value != stored[i]) return 2;
        if (bits.before != 3 || bits.after != 5 || bits.guard != 0x5a) return 3;
    }
    bits.value = 7;
    if (target()->value++ != 7 || bits.value != 0 || calls != 1) return 4;
    if (--target()->value != 7 || bits.value != 7 || calls != 2) return 5;
    if ((target()->value += touch()) != 0 || calls != 3) return 6;
    if (bits.after != 6 || bits.before != 3 || bits.guard != 0x5a) return 7;
    if ((target()->value = touch()) != 1 || calls != 4) return 8;
    return 0;
}
