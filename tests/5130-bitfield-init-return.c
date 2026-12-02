struct One { unsigned int a:3, b:5; } one = {3,17};
struct Two { unsigned int a:8, b:8; } two = {1,2};
struct Three { unsigned int a:8, b:8, c:8; } three = {1,2,3};
struct Four { unsigned int a:8, b:8, c:8, d:8; } four = {1,2,3,4};
struct Aligned { unsigned int a:3; unsigned int :0; unsigned int b:3; } aligned = {5,3};
struct One array[] = {{1,2},{3,4},{5,6}};

static struct One get1(void) { return one; }
static struct Two get2(void) { return two; }
static struct Three get3(void) { return three; }
static struct Four get4(void) { return four; }

int main(void)
{
    struct One local = {3,17};
    if (sizeof(local) != 1 || local.a != 3 || local.b != 17) return 1;
    if (one.a != 3 || one.b != 17) return 2;
    if (array[0].a != 1 || array[1].b != 4 || array[2].a != 5) return 3;
    if (get1().a != 3 || get1().b != 17) return 4;
    if (get2().a != 1 || get2().b != 2) return 5;
    if (get3().a != 1 || get3().b != 2 || get3().c != 3) return 6;
    if (get4().a != 1 || get4().b != 2 || get4().c != 3 || get4().d != 4) return 7;
    if (aligned.a != 5 || aligned.b != 3) return 8;
    return 0;
}
