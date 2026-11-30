static unsigned values[] = {0, 1, 0x0012, 0x1200, 0x1234, 0xff00, 0xffff};
static unsigned data[8];
static unsigned global;
static unsigned *pointer;
static long wide[] = {0x00800000L, (-2147483647L - 1), -8388608L, 2147483647L};
static long shifted[] = {128L, -32768L, -128L, 32767L};

unsigned copy(unsigned *p, unsigned *q) { return *p = *q; }
unsigned store(unsigned *p, unsigned v) { return *p = v; }
unsigned update(unsigned *p, unsigned v) { return *p += v; }
unsigned assign_add(unsigned *p, unsigned v) { return (*p = v) + 3; }
unsigned select(unsigned *p, unsigned v) { return (*p = v) ? 7 : 9; }
unsigned indexed(unsigned *p, unsigned i) { return p[i]; }
long shift16(long v) { return v >> 16; }
unsigned local(unsigned v)
{
    unsigned a[3];
    unsigned *p = a;
    a[0] = v;
    a[1] = v + 1;
    a[2] = v + 2;
    return p[0] ^ p[1] ^ p[2];
}

int main(void)
{
    unsigned i, j, a, b, expected;
    pointer = data;
    for (i = 0; i < 7; ++i) {
        a = values[i];
        global = a;
        if (global != a) return 1;
        if (store(pointer, a) != a || data[0] != a) return 2;
        if (assign_add(pointer + 1, a) != (unsigned)(a + 3)) return 3;
        if (data[1] != a) return 4;
        if (select(pointer + 2, a) != (a ? 7 : 9)) return 5;
        if (data[2] != a) return 6;
        if (copy(pointer + 3, pointer + 2) != a || data[3] != a) return 7;
        if (indexed(pointer, 3) != a) return 8;
        if (local(a) != (a ^ (unsigned)(a + 1) ^ (unsigned)(a + 2))) return 9;
        for (j = 0; j < 7; ++j) {
            b = values[j];
            data[4] = a;
            expected = a + b;
            if (update(pointer + 4, b) != expected || data[4] != expected) return 10;
            data[5] = a;
            if (data[5]++ != a || data[5] != (unsigned)(a + 1)) return 11;
            data[6] = b;
            if (data[6]-- != b || data[6] != (unsigned)(b - 1)) return 12;
        }
    }
    for (i = 0; i < 4; ++i)
        if (shift16(wide[i]) != shifted[i]) return 13;
    return 0;
}
