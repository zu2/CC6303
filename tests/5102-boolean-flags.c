static int values[] = {0, 1, 256, -1, -32767, 32767};
static int calls;
int tick(int a)
{
    ++calls;
    return a;
}

int both(int a, int b)
{
    return a && b;
}

int either(int a, int b)
{
    return a || b;
}

int and_or(int a, int b, int c)
{
    return (a && b) || c;
}

int and_nested_or(int a, int b, int c)
{
    return a && (b || c);
}

int or_and(int a, int b, int c)
{
    return (a || b) && c;
}

int or_nested_and(int a, int b, int c)
{
    return a || (b && c);
}

int choose(int a, int b, int c)
{
    return ((a || b) && c) ? 7 : 9;
}

int add_boolean(int a, int b)
{
    return (a || b) + 1;
}

int compare_boolean(int a, int b, int c)
{
    return (a && b) == c;
}

int compare_or(int a, int b, int c)
{
    return (a < b) || (b < c);
}

unsigned char tickbyte(unsigned char v)
{
    ++calls;
    return v;
}

int bounds(unsigned u, int v, unsigned char b, signed char c)
{
    if ((u < 0) || (u > 65535U)) return 1;
    if (!(u >= 0)) return 2;
    if (!(u <= 65535U)) return 3;
    if (v > 32767) return 4;
    if (!(v <= 32767)) return 5;
    if (b > 255) return 6;
    if (!(b <= 255)) return 7;
    if (c > 127) return 8;
    if (!(c <= 127)) return 9;
    if (((u >= 0) + 1) != 2) return 10;
    if (((u < 0) + 1) != 1) return 11;
    if (((v <= 32767) + 1) != 2) return 12;
    if (((v > 32767) + 1) != 1) return 13;
    if (((1 < 2) && u) != (u != 0)) return 14;
    if ((u || (1 < 2)) != 1) return 15;
    if (u || (1 < 2)) {} else return 16;
    if (u && (1 > 2)) return 17;
    calls=0; if (tickbyte(b) < 0) return 18;
    if (calls!=1) return 19;
    calls=0; if (u || tickbyte(b) > 255) { if (u==0) return 20; }
    if (calls!=(u==0)) return 21;
    return 0;
}
int main(void)
{
    int i, j, k, a, b, c, ta, tb, tc, r;
    for (i=0;i<6;++i) for (j=0;j<6;++j) for (k=0;k<6;++k) {
        a=values[i]; b=values[j]; c=values[k];
        if (bounds(a, b, c, c)) return 30;
        ta=(a!=0);tb=(b!=0);tc=(c!=0);
        if (both(a, b)!=(ta&tb)) return 1;
        if (either(a, b)!=(ta|tb)) return 2;
        if (and_or(a, b, c)!=((ta&tb)|tc)) return 3;
        if (and_nested_or(a, b, c)!=(ta&(tb|tc))) return 4;
        if (or_and(a, b, c)!=((ta|tb)&tc)) return 5;
        if (or_nested_and(a, b, c)!=(ta|(tb&tc))) return 6;
        if (choose(a, b, c)!=(((ta|tb)&tc)?7:9)) return 7;
        if (add_boolean(a, b)!=((ta|tb)+1)) return 8;
        if (compare_boolean(a, b, c)!=((ta&tb)==c)) return 9;
        if (compare_or(a, b, c)!=((a<b)|(b<c))) return 10;
        if (a || b) { if (!(ta|tb)) return 11; }
        else { if (ta|tb) return 12; }
        calls=0; r=a && tick(b); if (calls!=ta) return 13;
        if (r!=(ta&tb)) return 14;
        calls=0; r=a || tick(b); if (calls!=(1-ta)) return 15;
        if (r!=(ta|tb)) return 16;
        if (a || 0) { if (!ta) return 17; }
        if (a && 1) { if (!ta) return 18; }
        if (a || (unsigned char)b<=255) { } else return 19;
        if ((unsigned long)a < 0UL) return 31;
        if ((unsigned long)a > 0xffffffffUL) return 32;
        if (!((unsigned long)a <= 0xffffffffUL)) return 33;
        if (!((unsigned long)a >= 0UL)) return 34;
        if ((long)a > 2147483647L) return 35;
        if (!((long)a <= 2147483647L)) return 36;
    }
    return 0;
}
