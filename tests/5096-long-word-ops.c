static unsigned long add(unsigned long a, unsigned long b)
{
    return a + b;
}

static unsigned long mul(unsigned long a, unsigned long b)
{
    return a * b;
}

int main(void)
{
    if (add(0x12FFFFFFUL, 1UL) != 0x13000000UL)
        return 1;
    if (add(0xFFFFFFFFUL, 1UL) != 0UL)
        return 2;
    if (mul(0x0000FFFFUL, 0x0000FFFFUL) != 0xFFFE0001UL)
        return 3;
    if (mul(0x12345678UL, 0x00010203UL) != 0xF5C1F368UL)
        return 4;
    if (mul(0xFFFFFFFFUL, 0xFFFFFFFFUL) != 0x00000001UL)
        return 5;
    return 0;
}
