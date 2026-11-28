static unsigned char status;

int main(void)
{
    __asm__("ldaa #1");
    return !(status & 1) != 1;
}
