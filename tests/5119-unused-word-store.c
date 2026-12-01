static unsigned int values[10] = {
    0x1111, 1, 2, 3, 0x4444, 0x5555, 6, 7, 8, 0x9999
};
unsigned int *p = values + 1;
static unsigned int calls;

static void touch(void)
{
    ++calls;
}

static void store_global(void)
{
    p[0] = 0x0012;
    p[1] = 0x3400;
    p[2] = 0;
    touch();
}

static void store_argument(unsigned int *q, unsigned int a,
                           unsigned int b, unsigned int c, unsigned int d)
{
    if (a + b + c + d != 10)
        return;
    q[0] = 0x0056;
    q[1] = 0x7800;
    q[2] = 0;
    touch();
}

int main(void)
{
    store_global();
    store_argument(values + 6, 1, 2, 3, 4);
    return values[0] != 0x1111 || values[1] != 0x0012 ||
           values[2] != 0x3400 || values[3] != 0 ||
           values[4] != 0x4444 || values[5] != 0x5555 ||
           values[6] != 0x0056 || values[7] != 0x7800 ||
           values[8] != 0 || values[9] != 0x9999 || calls != 2;
}
