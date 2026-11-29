unsigned int mask = 0x100;

int main(void)
{
    unsigned char buf[254] = {0};

    if ((mask | buf[253]) != 256)
        return 1;
    if ((mask & buf[253]) != 0)
        return 2;
    if ((mask ^ buf[253]) != 256)
        return 3;
    if ((mask == buf[253]) != 0)
        return 4;
    if ((mask != buf[253]) != 1)
        return 5;
    if ((mask < buf[253]) != 0)
        return 6;
    if ((mask <= buf[253]) != 0)
        return 7;
    if ((mask > buf[253]) != 1)
        return 8;
    if ((mask >= buf[253]) != 1)
        return 9;
    return 0;
}
