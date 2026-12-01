static unsigned int word;
static unsigned char bytes[] = {0, 1, 0x80, 0xff};
static unsigned int words[] = {0, 1, 0x100, 0x1234, 0x8000, 0xffff};

static unsigned int either(unsigned char *p)
{
    return *p || word;
}

int main(void)
{
    unsigned int i, j;
    for (i = 0; i < sizeof(bytes) / sizeof(bytes[0]); ++i) {
        for (j = 0; j < sizeof(words) / sizeof(words[0]); ++j) {
            word = words[j];
            if (either(&bytes[i]) != (i != 0 || j != 0)) return 1;
        }
    }
    return 0;
}
