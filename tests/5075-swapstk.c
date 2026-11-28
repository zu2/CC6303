static int data[] = { 3, 7, 11 };

static int get(int i, int *p)
{
    return *(i + p);
}

int main(void)
{
    return get(1, data) != 7;
}
