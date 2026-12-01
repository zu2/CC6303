static unsigned char data[3] = { 0x12, 0x34, 0x56 };
unsigned char *p = data + 1;
static unsigned int calls;

static void touch(void)
{
    ++calls;
}

static void store(void)
{
    *p = 0;
    touch();
}

static unsigned int store_result(void)
{
    return (*p = 0) + 0x1234;
}

int main(void)
{
    store();
    if (data[0] != 0x12 || data[1] != 0 || data[2] != 0x56 || calls != 1)
        return 1;
    p = data + 2;
    if (store_result() != 0x1234)
        return 2;
    return data[0] != 0x12 || data[1] != 0 || data[2] != 0;
}
