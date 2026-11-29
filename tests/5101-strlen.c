#include <string.h>

static char text[258];

int main(void)
{
    unsigned int i;

    if (strlen("") != 0 || strlen("a") != 1)
        return 1;
    if (strlen("ab") != 2 || strlen("abc") != 3 || strlen("abcde") != 5)
        return 2;
    for (i = 0; i < 257; ++i)
        text[i] = 'x';
    if (strlen(text) != 257)
        return 3;
    if (strlen(text + 1) != 256)
        return 4;
    if (strlen(text + 2) != 255)
        return 5;
    return 0;
}
