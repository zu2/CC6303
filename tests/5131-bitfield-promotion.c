typedef int Plain;
typedef signed int Signed;
typedef Plain PlainAlias;
typedef Signed SignedAlias;
struct Defaults { int a:1; Plain b:1; PlainAlias c:1; signed int d:3; SignedAlias e:3; } defaults;

struct Bits { unsigned int narrow:3; signed int value:9; unsigned int full:16; } bits = {1,-7,1};

int main(void)
{
    defaults.a = 1;
    defaults.b = 1;
    defaults.c = 1;
    defaults.d = -1;
    defaults.e = -1;
    if (defaults.a != 1 || defaults.b != 1 || defaults.c != 1) return 11;
    if (defaults.d != -1 || defaults.e != -1) return 12;
    if (bits.value != -7) return 1;
    bits.value = -1;
    if (bits.value >= 0 || (unsigned int)bits.value != (unsigned int)-1) return 2;
    if (bits.narrow < -1 || (bits.narrow - 2) >= 0) return 3;
    if ((~bits.narrow) >= 0 || (bits.narrow & 1) < -1) return 4;
    if ((bits.narrow = 1) < -1 || bits.narrow++ < -1 || ++bits.narrow < -1) return 5;
    if (((1 ? bits.narrow : 0) - 4) >= 0) return 6;
    if (!((unsigned int)bits.narrow < -1) || !(bits.full < -1)) return 7;
    bits.value = 255;
    if (bits.value++ != 255 || bits.value != -256) return 8;
    if (--bits.value != 255 || bits.value != 255) return 9;
    if (bits.narrow != 3 || bits.full != 1) return 10;
    return 0;
}
