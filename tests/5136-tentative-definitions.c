int one[];
int one[];
extern int one[];

int later[];
int later[3];

struct Late;
struct Late object;
extern struct Late object;
struct Late { int value; };
struct Late object;

union LateUnion;
union LateUnion item;
union LateUnion { int value; char bytes[2]; };

struct Initialized;
struct Initialized initialized;
struct Initialized { int value; };
struct Initialized initialized = { 31 };

int values[];
int values[] = { 41, 42 };

static int internal;
extern int internal;

int main(void)
{
    if (one[0] || later[0] || later[2] || object.value || item.value || internal)
        return 1;
    if (initialized.value != 31 || values[0] != 41 || values[1] != 42)
        return 2;
    if (sizeof(later) != 6 || sizeof(object) != 2 || sizeof(item) != 2)
        return 3;
    one[0] = 11;
    later[2] = 13;
    object.value = 17;
    item.value = 19;
    internal = 23;
    if (one[0] != 11 || later[2] != 13 || object.value != 17 ||
        item.value != 19 || internal != 23)
        return 4;
    return 0;
}
