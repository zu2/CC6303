static long dec(long *p)
{
    return --*p;
}

int main(void)
{
    long n = 0x10000L;
    return dec(&n) != 0xffffL || n != 0xffffL;
}
