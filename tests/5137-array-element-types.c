#ifndef ARRAY_ELEMENT_ERROR
#define ARRAY_ELEMENT_ERROR 0
#endif

#if ARRAY_ELEMENT_ERROR == 1
struct Incomplete;
extern struct Incomplete bad[2];
#elif ARRAY_ELEMENT_ERROR == 2
union Incomplete;
extern union Incomplete bad[2];
#elif ARRAY_ELEMENT_ERROR == 3
extern int bad[2][];
#elif ARRAY_ELEMENT_ERROR == 4
typedef int Function(void);
extern Function bad[2];
#elif ARRAY_ELEMENT_ERROR == 5
extern void bad[2];
#elif ARRAY_ELEMENT_ERROR == 6
struct Incomplete;
extern struct Incomplete (*bad)[2];
#endif

struct Node;
struct Node *links[2];
typedef int Row[3];
Row matrix[2] = { { 1, 2, 3 }, { 4, 5, 6 } };
int (*unknown)[];
typedef int Callback(void);
Callback *callbacks[2];

int main(void)
{
    Row *p = matrix;
    if (p[1][2] != 6 || sizeof(matrix) != 12)
        return 1;
    if (sizeof(links) != 4 || sizeof(unknown) != 2 || sizeof(callbacks) != 4)
        return 2;
    return 0;
}
