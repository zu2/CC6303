struct Packet { int length; char data[]; };
union Inner { struct Packet packet; long value; };
union Outer { union Inner inner; long value; };

#if FLEX_ARRAY_ERROR == 1
extern struct Packet bad[2];
#elif FLEX_ARRAY_ERROR == 2
extern union Inner bad[2];
#elif FLEX_ARRAY_ERROR == 3
extern union Outer bad[2];
#elif FLEX_ARRAY_ERROR == 4
struct Bad { struct Packet member; };
#elif FLEX_ARRAY_ERROR == 5
struct Bad { union Outer member; };
#elif FLEX_ARRAY_ERROR == 6
extern union Outer (*bad)[2];
#endif

struct Packet packet;
union Outer outer;
struct Packet *links[2];
struct Fixed { int length; char data[2]; } fixed[2];

int main(void)
{
    packet.length = 5;
    outer.inner.packet.length = 7;
    links[0] = &packet;
    links[1] = &outer.inner.packet;
    fixed[1].data[1] = 9;
    if (links[0]->length != 5 || links[1]->length != 7 || fixed[1].data[1] != 9)
        return 1;
    if (sizeof(packet) != 2 || sizeof(outer) != 4 || sizeof(fixed) != 8)
        return 2;
    return 0;
}
