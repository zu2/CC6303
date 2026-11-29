static int check_store(void)
{
    char buf[259];
    buf[258] = 'C';
    buf[255] = 'A';
    buf[256] = 'B';
    return buf[258] != 'C';
}

static int check_load(void)
{
    char buf[259] = {0};
    buf[256] = 'B';
    return buf[255] != 0;
}

int main(void)
{
    if (check_store())
        return 1;
    if (check_load())
        return 2;
    return 0;
}
