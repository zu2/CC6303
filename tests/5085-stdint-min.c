#include <stdint.h>

int main(void)
{
    if (sizeof(INT16_MIN) != sizeof(int16_t) || INT16_MIN / 2 != -16384)
        return 1;
    return sizeof(INT32_MIN) != sizeof(int32_t) || INT32_MIN / 2 != -1073741824L;
}
