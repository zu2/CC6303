/* From target-flex/tests, after building libflex.a:
 * cc68 -m6800 -o test-putchar putchar.c ../lib/libflex.a
 * emu6800 6800 test-putchar /dev/null
 */
extern int putchar(int);

static unsigned char output, newlines;
static unsigned int before, after;

/* Install stand-ins for the FLEX console calls in emulator RAM. */
static void outch(void)
{
    __asm__("staa %v", output);
}

static void pcrlf(void)
{
    ++newlines;
}

int main(void)
{
    __asm__("ldaa #$7e\nstaa $ad18\nstaa $ad24\n"
            "ldx #%v\nstx $ad19\nldx #%v\nstx $ad25", outch, pcrlf);

    __asm__("sts %v", before);
    if (putchar(0x1e9) != 0xe9 || output != 0xe9)
        return 1;
    if (putchar('\n') != '\n' || newlines != 1)
        return 2;
    __asm__("sts %v", after);
    return after != before;
}
