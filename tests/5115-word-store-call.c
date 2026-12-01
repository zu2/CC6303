struct record {
    unsigned char before;
    unsigned int value;
    unsigned char after;
};

static struct record data = {0x56, 0, 0x78};
unsigned int *p = &data.value;
static unsigned int calls;

static unsigned int next_value(void)
{
    return 0x1200 + ++calls;
}

static unsigned int store(void)
{
    return *p = next_value();
}

int main(void)
{
    if (store() != 0x1201 || store() != 0x1202)
        return 1;
    return data.value != 0x1202 || data.before != 0x56 ||
           data.after != 0x78 || calls != 2;
}
