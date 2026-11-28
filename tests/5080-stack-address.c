int atoi();

int main(void)
{
    char buf[257] = { 0 };
    buf[255] = '1';
    return atoi(&buf[255]) != 1;
}
