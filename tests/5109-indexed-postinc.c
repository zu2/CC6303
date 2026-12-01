static unsigned char bytes[6] = {1, 2, 3, 7, 5, 6};

static unsigned int increment(void)
{
    return bytes[3]++;
}

int main(void)
{
    if (increment() != 7)
        return 1;
    return bytes[0] != 1 || bytes[1] != 2 || bytes[2] != 3 ||
           bytes[3] != 8 || bytes[4] != 5 || bytes[5] != 6;
}
