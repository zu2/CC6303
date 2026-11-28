static int leave(int n)
{
    {
        int value = n + 1;
        if (value == 4)
            goto done;
        return value;
    }
done:
    return n;
}

int main(void)
{
    return leave(3) != 3 || leave(5) != 6;
}
