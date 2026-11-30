static unsigned char bytes[302];
unsigned char *p = bytes;

static void clear_bytes(void)
{
    p[256] = 0;
    p[300] = 0;
}

int main(void)
{
    bytes[255] = 1;
    bytes[256] = 2;
    bytes[257] = 3;
    bytes[299] = 4;
    bytes[300] = 5;
    bytes[301] = 6;
    clear_bytes();
    return bytes[255] != 1 || bytes[256] != 0 || bytes[257] != 3 ||
           bytes[299] != 4 || bytes[300] != 0 || bytes[301] != 6;
}
