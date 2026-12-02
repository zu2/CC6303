unsigned int n, done;
unsigned char byte;
struct block { unsigned char data[256]; };
struct block blocks[3], *p;
struct pair { unsigned char data[2]; } pairs[3], *q;
_Bool truth;

static void global_up(void) { n++; done = 9; }
static void global_down(void) { n--; done = 10; }
static void word_up(unsigned int *q) { (*q)++; done = 1; }
static void word_down(unsigned int *q) { (*q)--; done = 2; }
static void byte_up(unsigned char *q) { (*q)++; done = 3; }
static void byte_down(unsigned char *q) { (*q)--; done = 4; }
static void pointer_up(void) { p++; done = 5; }
static void pointer_down(void) { p--; done = 6; }
static unsigned int local_up(unsigned int x) { x++; done = 7; return x; }
static unsigned int local_down(unsigned int x) { x--; done = 8; return x; }
static unsigned int old_value(void) { return n++; }
static unsigned int condition(void) { if (n++) return 1; return 0; }
static unsigned int sum(void) { return n++ + 0x1234; }
static void pair_up(void) { q++; }
static void pair_down(void) { q--; }
static struct pair *pair_old(void) { return q++; }
static void bool_up(_Bool *q) { (*q)++; }
static void bool_down(_Bool *q) { (*q)--; }
static _Bool bool_old(_Bool *q) { return (*q)++; }
static unsigned char local_byte(unsigned char x) { x++; return x; }
static unsigned char local_byte_down(unsigned char x) { x--; return x; }
static _Bool local_bool(_Bool x) { x++; return x; }

static unsigned int values[] = {0, 1, 0x7fff, 0x8000, 0xfffe, 0xffff};

int main(void)
{
    unsigned int i, v;
    for (i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        v = values[i];
        n = v;
        global_up();
        if (n != (unsigned int)(v + 1) || done != 9) return 12;
        n = v;
        global_down();
        if (n != (unsigned int)(v - 1) || done != 10) return 13;
        n = v;
        word_up(&n);
        if (n != (unsigned int)(v + 1) || done != 1) return 1;
        n = v;
        word_down(&n);
        if (n != (unsigned int)(v - 1) || done != 2) return 2;
        byte = (unsigned char)v;
        byte_up(&byte);
        if (byte != (unsigned char)(v + 1) || done != 3) return 3;
        byte = (unsigned char)v;
        byte_down(&byte);
        if (byte != (unsigned char)(v - 1) || done != 4) return 4;
        if (local_up(v) != (unsigned int)(v + 1) || done != 7) return 5;
        if (local_down(v) != (unsigned int)(v - 1) || done != 8) return 6;
        n = v;
        if (old_value() != v || n != (unsigned int)(v + 1)) return 7;
        n = v;
        if (condition() != (v != 0) || n != (unsigned int)(v + 1)) return 8;
        n = v;
        if (sum() != (unsigned int)(v + 0x1234) || n != (unsigned int)(v + 1)) return 9;
        if (local_byte((unsigned char)v) != (unsigned char)(v + 1)) return 14;
        if (local_byte_down((unsigned char)v) != (unsigned char)(v - 1)) return 21;
        if (local_bool(v != 0) != 1) return 22;
        truth = v != 0;
        bool_up(&truth);
        if (truth != 1) return 15;
        truth = v != 0;
        bool_down(&truth);
        if (truth != (v == 0)) return 16;
        truth = v != 0;
        if (bool_old(&truth) != (v != 0) || truth != 1) return 17;
    }
    p = blocks;
    pointer_up();
    if (p != blocks + 1 || done != 5) return 10;
    p = blocks + 1;
    pointer_down();
    if (p != blocks || done != 6) return 11;
    q = pairs;
    pair_up();
    if (q != pairs + 1) return 18;
    pair_down();
    if (q != pairs) return 19;
    if (pair_old() != pairs || q != pairs + 1) return 20;
    return 0;
}
