struct Outer {
    unsigned char first;
    struct { unsigned int low:3; signed int value:9; unsigned int high:4; };
    unsigned char last;
} outer;
union Value { signed int value:9; unsigned char bytes[2]; } value;
struct Partial {
    struct { unsigned int a:3; };
    struct { unsigned int b:3; };
    unsigned char last;
} partial = {5,3,90};

int main(void)
{
    struct Partial local = {3,5,165};
    if (partial.a != 5 || partial.b != 3 || partial.last != 90) return 7;
    if (local.a != 3 || local.b != 5 || local.last != 165) return 8;
    outer.first = 0xa5;
    outer.last = 0x5a;
    outer.low = 5;
    outer.high = 9;
    if ((outer.value = -7) != -7 || outer.value != -7) return 1;
    if (outer.value++ != -7 || outer.value != -6) return 2;
    if (outer.low != 5 || outer.high != 9) return 3;
    if (outer.first != 0xa5 || outer.last != 0x5a) return 4;
    value.value = -7;
    if (value.value != -7) return 5;
    if (value.bytes[0] != 0xf9 || (value.bytes[1] & 1) != 1) return 6;
    return 0;
}
