int main(void)
{
    signed char x = -2;
    signed char *p = &x;
    signed char expected = -1;

    if (expected != ++*p)
        return 1;
    x = 0;
    return expected != --*p;
}
