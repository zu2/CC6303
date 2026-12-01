struct record {
    unsigned char prefix[256];
    unsigned int first;
    unsigned char gap[42];
    unsigned int second;
    unsigned char tail;
};

static struct record data;
static struct record *p = &data;

static unsigned int store_first(void)
{
    return p->first = 0x2345;
}

static unsigned int store_second(void)
{
    return p->second = 0x1234;
}

int main(void)
{
    data.prefix[255] = 0x56;
    data.gap[0] = 0x67;
    data.gap[41] = 0x78;
    data.tail = 0x89;
    if (store_first() != 0x2345 || store_second() != 0x1234)
        return 1;
    return data.first != 0x2345 || data.second != 0x1234 ||
           data.prefix[255] != 0x56 || data.gap[0] != 0x67 ||
           data.gap[41] != 0x78 || data.tail != 0x89 || p != &data;
}
