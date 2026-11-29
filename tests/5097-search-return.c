#include <string.h>

static const char text[] = "abac";

int main(void)
{
    if (strchr(text, 'a') != text)
        return 1;
    if (strchr(text, 'c') != text + 3)
        return 2;
    if (strchr(text, 0) != text + 4)
        return 3;
    if (strchr(text, 'z') != NULL)
        return 4;
    if (memchr(text, 'c', 3) != NULL)
        return 5;
    if (memchr(text, 'c', 4) != text + 3)
        return 6;
    if (memchr(text, 'a', 0) != NULL)
        return 7;
    return 0;
}
