#include <stdint.h>

int main(void)
{
    return UINT_LEAST8_MAX != 255 || UINT_FAST8_MAX != 65535U;
}
