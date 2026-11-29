static unsigned long negate(unsigned long value)
{
    return -value;
}

static unsigned long complement(unsigned long value)
{
    return ~value;
}

int main(void)
{
    if (negate(0UL) != 0UL || negate(1UL) != 0xFFFFFFFFUL)
        return 1;
    if (negate(0x00010000UL) != 0xFFFF0000UL)
        return 2;
    if (negate(0x12345678UL) != 0xEDCBA988UL)
        return 3;
    if (negate(0x80000000UL) != 0x80000000UL)
        return 4;
    if (complement(0UL) != 0xFFFFFFFFUL)
        return 5;
    if (complement(0x12345678UL) != 0xEDCBA987UL)
        return 6;
    if (complement(0xFFFFFFFFUL) != 0UL)
        return 7;
    return 0;
}
