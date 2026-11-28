int main(void)
{
    unsigned char x = 4;
    unsigned char expected = 254;
    int divisor = -2;

    if (expected != (x /= divisor))
        return 1;

    x = 128;
    expected = 0;
    return expected != (x *= 2);
}
