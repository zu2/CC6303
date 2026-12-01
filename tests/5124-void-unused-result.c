static unsigned int n, m, calls;
static unsigned int values[] = {0, 1, 0x7fff, 0x8000, 0xfffe, 0xffff};

static unsigned int other(void) { (void)n++; return m; }
static void last(void) { (void)n--; }
static unsigned int comma(void) { return ((void)n++, m); }
static void twice(void) { (void)(void)n++; }
static unsigned int touch(void) { calls++; return 7; }
static void call(void) { (void)touch(); }
static void constant(void) { (void)1; }
static unsigned int constant_return(void) { (void)1; return 2; }
static unsigned int constant_comma(void) { return ((void)1, 2); }
static unsigned int add_constant(unsigned int x) { return x + ((void)1, 2); }

int main(void)
{
    unsigned int i, v, count;
    constant();
    if (constant_return() != 2 || constant_comma() != 2) return 6;
    for (i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        v = values[i];
        if (add_constant(v) != (unsigned int)(v + 2)) return 7;
        n = v; m = 0x1234;
        if (other() != m || n != (unsigned int)(v + 1)) return 1;
        n = v;
        last();
        if (n != (unsigned int)(v - 1)) return 2;
        n = v;
        if (comma() != m || n != (unsigned int)(v + 1)) return 3;
        n = v;
        twice();
        if (n != (unsigned int)(v + 1)) return 4;
        call();
        if (calls != i + 1) return 5;
    }
    count = 0;
    for (n = 0; n < 5; (void)n++) {
        if (n == 2) continue;
        count++;
    }
    return n != 5 || count != 4;
}
