static unsigned int n, m, calls;
static unsigned int values[] = {0, 1, 0x7fff, 0x8000, 0xfffe, 0xffff};

static unsigned int other(void) { n++; return m; }
static void last(void) { n++; }
static unsigned int old(void) { return n++; }
static unsigned int comma(void) { return (n++, m++); }
static unsigned int choose(void)
{
    switch (n++) {
        case 0: return 10;
        case 0xffff: return 20;
        default: return 30;
    }
}

static unsigned int touch(void) { calls++; return 7; }
static unsigned int constant_and(void) { return (1, 1) && 1; }
static unsigned int constant_or(void) { return (1, 0) || 0; }
static unsigned int constant_choose(void) { return (1, 0) ? touch() : 8; }
static unsigned int add_constant(unsigned int x) { return x + (1, 2); }
static unsigned int add_call(unsigned int x) { return x + (touch(), 2); }

int main(void)
{
    unsigned int i, v, count;
    if (constant_and() != 1 || constant_or() != 0 ||
        constant_choose() != 8 || calls != 0) return 14;
    for (i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        v = values[i];
        if (add_constant(v) != (unsigned int)(v + 2)) return 15;
        if (add_call(v) != (unsigned int)(v + 2) || calls != i + 1) return 16;
        n = v; m = 0x1234;
        if (other() != m || n != (unsigned int)(v + 1)) return 1;
        n = v;
        last();
        if (n != (unsigned int)(v + 1)) return 2;
        n = v;
        if (old() != v || n != (unsigned int)(v + 1)) return 3;
        n = v;
        if (comma() != 0x1234 || n != (unsigned int)(v + 1) || m != 0x1235) return 4;
        n = v;
        if (choose() != (v == 0 ? 10 : v == 0xffff ? 20 : 30)) return 5;
        if (n != (unsigned int)(v + 1)) return 6;
        n = v; m = 0;
        if (n++ && m++) return 7;
        if (n != (unsigned int)(v + 1) || m != (v != 0)) return 8;
        n = v; m = 0;
        if (!(n++ || ++m)) return 9;
        if (n != (unsigned int)(v + 1) || m != (v == 0)) return 10;
    }
    count = 0;
    for (n = 0; n < 5; n++) {
        if (n == 2) continue;
        count++;
    }
    if (n != 5 || count != 4) return 11;
    n = 0;
    for (n++; n < 4; n++) m = n;
    if (n != 4 || m != 3) return 12;
    n = 0; m = 0;
    if ((n++, (m++, n + m)) != 2 || n != 1 || m != 1) return 13;
    return 0;
}
