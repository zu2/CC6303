static unsigned char bytes[6] = {1, 2, 3, 4, 5, 6};

/* Keep p beyond the pshindvx0..7 helper patterns. */
static unsigned char store(unsigned char *p, unsigned a, unsigned b,
                           unsigned c, unsigned d)
{
    return p[3] = 0x12;
}

int main(void)
{
    if (store(bytes, 0, 0, 0, 0) != 0x12)
        return 1;
    return bytes[0] != 1 || bytes[1] != 2 || bytes[2] != 3 ||
           bytes[3] != 0x12 || bytes[4] != 5 || bytes[5] != 6;
}
