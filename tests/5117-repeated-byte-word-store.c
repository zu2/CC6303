static unsigned int values[4] = {0x55AA, 0, 0, 0xAA55};
unsigned int *p = values + 1;

static unsigned int store_first(void)
{
    return *p = 0x1212;
}

static unsigned int store_second(void)
{
    return *p = 0xFFFF;
}

int main(void)
{
    if (store_first() != 0x1212)
        return 1;
    p = values + 2;
    if (store_second() != 0xFFFF)
        return 2;
    return values[0] != 0x55AA || values[1] != 0x1212 ||
           values[2] != 0xFFFF || values[3] != 0xAA55;
}
