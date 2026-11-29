int main(void)
{
    char buf[258];
    buf[257] = 'A';
    return buf[257] != 'A';
}
