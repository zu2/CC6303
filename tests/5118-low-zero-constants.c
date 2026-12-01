static unsigned int values[4] = {0x55AA, 0, 0, 0xAA55};
unsigned int *p = values + 1;

static unsigned int store_global(void)
{
    return *p = 0x1200;
}

static unsigned int store_argument(unsigned int *q, unsigned int a,
                                   unsigned int b, unsigned int c,
                                   unsigned int d)
{
    if (a + b + c + d != 10)
        return 0;
    return *q = 0x3400;
}

static int check_constants(unsigned int a, unsigned int b)
{
    return a == 0xFF00 && b == 0x0100;
}

int main(void)
{
    if (store_global() != 0x1200)
        return 1;
    if (store_argument(values + 2, 1, 2, 3, 4) != 0x3400)
        return 2;
    if (!check_constants(0xFF00, 0x0100))
        return 3;
    return values[0] != 0x55AA || values[1] != 0x1200 ||
           values[2] != 0x3400 || values[3] != 0xAA55;
}
