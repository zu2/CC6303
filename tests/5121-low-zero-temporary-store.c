struct record {
    unsigned char prefix[256];
    unsigned int first;
    unsigned char gap[42];
    unsigned int second;
    unsigned char tail;
};

static struct record data;

static unsigned int store(struct record *p, unsigned int a,
                          unsigned int b, unsigned int c, unsigned int d)
{
    unsigned int result;
    p->first = 0x1200;
    result = (p->second = 0x3400);
    return result + p->first + a + b + c + d;
}

int main(void)
{
    data.prefix[255] = 0x56;
    data.gap[0] = 0x67;
    data.gap[41] = 0x78;
    data.tail = 0x89;
    if (store(&data, 1, 2, 3, 4) != 0x460a)
        return 1;
    return data.first != 0x1200 || data.second != 0x3400 ||
           data.prefix[255] != 0x56 || data.gap[0] != 0x67 ||
           data.gap[41] != 0x78 || data.tail != 0x89;
}
