#include <stdarg.h>

struct Pair;
struct Triple;
union Word;
struct Unused;
int unused(struct Unused value);
int sum(int first, struct Pair pair, int last);
int triple(struct Triple value, int last);
int word(union Word value, int last);
int variadic(struct Pair pair, ...);

struct Pair { int x, y; };
struct Triple { char x, y, z; };
union Word { int n; char bytes[2]; };

#if PARAMETER_ERROR == 1
struct Missing;
int bad(struct Missing value) { return 0; }
#elif PARAMETER_ERROR == 2
union Missing;
int bad(union Missing value) { return 0; }
#elif PARAMETER_ERROR == 3
struct Large { int x, y, z; };
int bad(struct Large value) { return 0; }
#endif

int main(void)
{
    struct Pair pair;
    struct Triple three;
    union Word value;
    int (*call)(int, struct Pair, int) = sum;
    pair.x = 7;
    pair.y = 11;
    three.x = 2;
    three.y = 3;
    three.z = 5;
    value.n = 19;
    if (sum(2, pair, 3) != 23 || call(3, pair, 4) != 25)
        return 1;
    if (triple(three, 7) != 17 || word(value, 4) != 23)
        return 2;
    if (variadic(pair, 13) != 31 || variadic(pair, 17) != 35)
        return 3;
    return 0;
}

int sum(int first, struct Pair pair, int last)
{
    return first + pair.x + pair.y + last;
}

int triple(struct Triple value, int last)
{
    return value.x + value.y + value.z + last;
}

int word(union Word value, int last)
{
    return value.n + last;
}

int variadic(struct Pair pair, ...)
{
    va_list ap;
    int result;
    va_start(ap, pair);
    result = pair.x + pair.y + va_arg(ap, int);
    va_end(ap);
    return result;
}
