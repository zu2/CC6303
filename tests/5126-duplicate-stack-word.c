unsigned int seed, received;

static void take(unsigned int value)
{
    received = value;
}

static unsigned int forward(void)
{
    unsigned int value = seed;
    take(value);
    return value;
}

static unsigned int values[] = {0, 1, 0xff, 0x100, 0x1234, 0xff00, 0xffff};

int main(void)
{
    unsigned int i;
    for (i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        seed = values[i];
        received = ~seed;
        if (forward() != seed) return 1;
        if (received != seed) return 2;
    }
    return 0;
}
