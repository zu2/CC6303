struct Bits { unsigned u:3; signed int s:4; };
struct Bits bits;
int calls;

int touch(void)
{
    ++calls;
    return 0;
}

#if SIZEOF_BITFIELD_ERROR == 1
unsigned invalid(void) { return sizeof(bits.u); }
#elif SIZEOF_BITFIELD_ERROR == 2
unsigned invalid(void) { return sizeof((bits.u)); }
#elif SIZEOF_BITFIELD_ERROR == 3
unsigned invalid(struct Bits *p) { return sizeof(p->u); }
#endif

int main(void)
{
    bits.u = 5;
    bits.s = -3;
    if (sizeof((0, bits.u)) != sizeof(unsigned int) ||
        sizeof((0, bits.s)) != sizeof(int))
        return 1;
    if (sizeof((touch(), bits.u)) != sizeof(unsigned int) ||
        sizeof((bits.u = 6)) != sizeof(unsigned int) ||
        sizeof(bits.u++) != sizeof(unsigned int))
        return 2;
    if (calls != 0 || bits.u != 5)
        return 3;
    if ((touch(), bits.u) != 5 || calls != 1 || (0, bits.s) != -3)
        return 4;
    if (sizeof((0, (0, bits.u))) != sizeof(unsigned int))
        return 5;
    return 0;
}
