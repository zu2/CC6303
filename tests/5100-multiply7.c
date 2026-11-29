static unsigned int times7(unsigned int value)
{
    return value * 7U;
}

int main(void)
{
    unsigned int value = 0;
    unsigned int expected = 0;

    do {
        if (times7(value) != expected)
            return 1;
        expected += 7U;
        ++value;
    } while (value != 0);
    return 0;
}
