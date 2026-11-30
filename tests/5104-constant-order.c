unsigned zero(void) { return 0; }
unsigned one(void) { return 1; }
unsigned low(void) { return 0x0012; }
unsigned high(void) { return 0x1200; }
unsigned word(void) { return 0x1234; }
unsigned same(void) { return 0x1212; }
unsigned ones(void) { return 0xffff; }
unsigned left15(unsigned v) { return v << 15; }
unsigned right15(unsigned v) { return v >> 15; }
int nonnegative(int v) { return v >= 0; }
unsigned maskzero(unsigned v) { return v & 0; }
long shiftlong(long v) { return v << 16; }

struct pair { unsigned pad, value; };
void store_constant(struct pair *p) { p->value = 0x1234; }

int main(void)
{
    static unsigned values[] = {0, 1, 0x0012, 0x1200, 0x1234, 0x8000, 0xffff};
    unsigned i, v, data[7];
    struct pair p;

    if (zero() != 0 || one() != 1) return 1;
    if (low() != 0x0012 || high() != 0x1200) return 2;
    if (word() != 0x1234 || same() != 0x1212 || ones() != 0xffff) return 3;
    if (!low() || !high() || zero()) return 4;
    data[0] = 0;
    data[1] = 1;
    data[2] = 0x0012;
    data[3] = 0x1200;
    data[4] = 0x1234;
    data[5] = 0x8000;
    data[6] = 0xffff;
    p.pad = 0xabcd;
    store_constant(&p);
    if (p.pad != 0xabcd || p.value != 0x1234) return 5;
    for (i = 0; i < 7; ++i) {
        v = values[i];
        if (data[i] != v) return 6;
        if (left15(v) != ((v & 1) ? 0x8000 : 0)) return 7;
        if (right15(v) != ((v & 0x8000) ? 1 : 0)) return 8;
        if (nonnegative((int)v) != ((v & 0x8000) == 0)) return 9;
        if (maskzero(v) != 0) return 10;
    }
    if (shiftlong(0x1234L) != 0x12340000L) return 11;
    return 0;
}
