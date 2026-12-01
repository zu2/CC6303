static long values[4] = {1, 2, 3, 4};
long *p = values;

static int store_global(long value, int n)
{
    ++n;
    *p = value;
    return n;
}

static int store_pointer(long *q, long value, int n)
{
    ++n;
    *q = value;
    return n;
}

static long store_result(long *q, long value)
{
    return *q = value;
}

int main(void)
{
    if (store_global(0x12345678L, 7) != 8)
        return 1;
    if (store_pointer(values + 2, 0x23456789L, 9) != 10)
        return 2;
    if (store_result(values + 1, 0x3456789AL) != 0x3456789AL)
        return 3;
    return values[0] != 0x12345678L || values[1] != 0x3456789AL ||
           values[2] != 0x23456789L || values[3] != 4;
}
