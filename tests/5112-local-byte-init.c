static unsigned int assign(void)
{
    unsigned char c;
    return (c = 7) + 300;
}

int main(void)
{
    unsigned int saved = 0x1200;

    if (assign() != 307)
        return 1;
    return saved != 0x1200;
}
