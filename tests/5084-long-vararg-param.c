static int check(long n, ...)
{
    ++n;
    if (n != 2)
        return 1;
    --n;
    return n != 1;
}

int main(void)
{
    return check(1L, 0);
}
