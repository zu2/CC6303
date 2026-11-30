/* 6800 peephole: keep a nonzero offset to avoid dopulxstb. */
static unsigned char bytes[5] = {1, 2, 3, 4, 5};
unsigned char *p = bytes;

int main(void)
{
    __asm__("ldab %v+1\n"
            "ldaa %v\n"
            "pshb\n"
            "psha\n"
            "ldab #$12\n"
            "jsr dopulx\n"
            "stab $03,x", p, p);

    return bytes[0] != 1 || bytes[1] != 2 || bytes[2] != 3 ||
           bytes[3] != 0x12 || bytes[4] != 5;
}
