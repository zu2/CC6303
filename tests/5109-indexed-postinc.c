static unsigned char bytes[6] = {1, 2, 3, 7, 5, 6};

static unsigned int increment(void)
{
    __asm__("clra\n"
            "ldx #%v\n"
            "ldab $03,x\n"
            "stab @tmp1\n"
            "incb\n"
            "stab $03,x\n"
            "ldab @tmp1", bytes);
    return __AB__;
}

int main(void)
{
    if (increment() != 7)
        return 1;
    return bytes[0] != 1 || bytes[1] != 2 || bytes[2] != 3 ||
           bytes[3] != 8 || bytes[4] != 5 || bytes[5] != 6;
}
