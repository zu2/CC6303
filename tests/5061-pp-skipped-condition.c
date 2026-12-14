#if 0
#if 1 / 0 /*
#endif
*/
#error wrong nested branch
#endif
#else
#define OUTER_OK 1
#endif

#if 1
#define FIRST_OK 2
#elif 1 / 0
#error wrong elif branch
#endif

#if 0
#elif 6 / 2 == 3
#define ELIF_OK 4
#endif

/* A comment before a directive is whitespace. */ #define COMMENT_OK 8

#ifdef /* before the name */ COMMENT_OK
#if defined /* before the operand */ (COMMENT_OK)
#define DEFINED_OK 16
#endif
#endif /* still part of the directive
          even on a second line */

#if 0
/*
#endif
*/
#error a comment cannot end the skipped group
#define UNUSED /*
#endif
*/
#error a comment in a skipped directive cannot end the group
#endif

int main(void)
{
    int result = OUTER_OK + FIRST_OK + ELIF_OK + COMMENT_OK + DEFINED_OK;

    return result != 31;
}
