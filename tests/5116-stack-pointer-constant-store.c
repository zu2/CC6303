static unsigned int values[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static unsigned int calls;

static void touch(void)
{
    ++calls;
}

static unsigned int store_argument(unsigned int *p)
{
    *p = 0x1234;
    return p[2] = 0x2345;
}

static unsigned int store_local(void)
{
    unsigned int *p = values + 4;
    touch();
    *p = 0x3456;
    return p[2] = 0x4567;
}

int main(void)
{
    if (store_argument(values) != 0x2345 || store_local() != 0x4567)
        return 1;
    return values[0] != 0x1234 || values[1] != 2 ||
           values[2] != 0x2345 || values[3] != 4 ||
           values[4] != 0x3456 || values[5] != 6 ||
           values[6] != 0x4567 || values[7] != 8 || calls != 1;
}
