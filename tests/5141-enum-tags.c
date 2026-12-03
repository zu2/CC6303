enum Item;
enum Item *link;
enum Item { FIRST = 3, SECOND = 5 };
enum Item;
enum Item item;
int Item;
enum { ANONYMOUS = 7 };

#if ENUM_TAG_ERROR == 1
enum Item { DUPLICATE = 9 };
#elif ENUM_TAG_ERROR == 2
struct Item { int n; };
#elif ENUM_TAG_ERROR == 3
union Item { int n; };
#elif ENUM_TAG_ERROR == 4
enum Forward;
struct Forward { int n; };
#elif ENUM_TAG_ERROR == 5
struct Item;
#elif ENUM_TAG_ERROR == 6
union Item;
#elif ENUM_TAG_ERROR == 7
struct Other { int n; };
enum Other { WRONG_KIND = 9 };
#endif

int main(void)
{
    enum Item { LOCAL = 11 } local;
    local = LOCAL;
    item = SECOND;
    link = &item;
    Item = ANONYMOUS;
    if (local != 11 || *link != 5 || Item != 7)
        return 1;
    if (sizeof(item) != 2 || sizeof(local) != 2)
        return 2;
    return 0;
}
