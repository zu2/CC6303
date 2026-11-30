static unsigned char bytes[6] = {1, 2, 3, 4, 5, 6};
unsigned char *p = bytes;

int main(void)
{
    p[3] = 0x12;
    return bytes[0] != 1 || bytes[1] != 2 || bytes[2] != 3 ||
           bytes[3] != 0x12 || bytes[4] != 5 || bytes[5] != 6;
}
