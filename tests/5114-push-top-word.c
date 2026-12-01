static unsigned int calls;

static void touch(void)
{
    ++calls;
}

static unsigned int sum(unsigned int a, unsigned int b)
{
    return a + b;
}

static unsigned int duplicate(void)
{
    unsigned int value = 0x1234;
    touch();
    return sum(value, value);
}

int main(void)
{
    if (duplicate() != 0x2468)
        return 1;
    return calls != 1;
}
