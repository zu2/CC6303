#include <stdlib.h>

int main(void)
{
    static long input[] = {
        -2147483647L, -65536L, -32768L, -256L, -1L,
        0L, 1L, 128L, 256L, 32768L, 65536L, 8388608L, 2147483647L
    };
    unsigned v = 0, expected, i;
    long x, result;

    do {
        /* abs(INT_MIN) cannot be represented as an int. */
        if (v != 0x8000) {
            expected = (v & 0x8000) ? (unsigned)(0 - v) : v;
            if ((unsigned)abs((int)v) != expected)
                return 1;
        }
        ++v;
    } while (v != 0);
    for (i = 0; i < sizeof(input) / sizeof(input[0]); ++i) {
        x = input[i];
        result = x < 0 ? -x : x;
        if (labs(x) != result)
            return 2;
    }
    return 0;
}
