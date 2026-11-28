static long n = 1;

int main(void)
{
    if (n++ != 1 || n != 2)
        return 1;
    if (n-- != 2 || n != 1)
        return 2;
    return 0;
}
