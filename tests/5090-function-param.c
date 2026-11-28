static int value(void)
{
    return 7;
}

static int call(int f(void))
{
    return f();
}

int main(void)
{
    return call(value) != 7;
}
