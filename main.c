#include <stdio.h>
#include <string.h>

char *match_is(char *pattern, char *str) {
    if (!str) return NULL;
    long str_len = strlen(str);
    long pattern_len = strlen(pattern);
    if (str_len >= pattern_len) {
        return memcmp(str, pattern, pattern_len) == 0 ? str + pattern_len : NULL;
    } else {
        return NULL;
    }
}

#define STR_IMPL(...) #__VA_ARGS__
#define STR(...) STR_IMPL(__VA_ARGS__)

#define EVAL1(...) __VA_ARGS__
#define EVAL2(...) EVAL1(EVAL1(__VA_ARGS__))
#define EVAL3(...) EVAL2(EVAL2(__VA_ARGS__))
#define EVAL4(...) EVAL3(EVAL3(__VA_ARGS__))
#define EVAL5(...) EVAL4(EVAL4(__VA_ARGS__))
#define EVAL6(...) EVAL5(EVAL5(__VA_ARGS__))
#define EVAL(...) EVAL6(EVAL6(__VA_ARGS__))

#define CONCAT_IMPL(a, ...) a##__VA_ARGS__
#define CONCAT(a, ...) CONCAT_IMPL(a, __VA_ARGS__)


#define _drop_Seq(...) ()
#define _drop_Alt(...) ()
#define _drop_Opt(...) ()
#define _drop_Rep(...) ()
#define _drop_Is(...) ()

#define _extract_Seq(...) (Seq(__VA_ARGS__))
#define _extract_Alt(...) (Alt(__VA_ARGS__))
#define _extract_Opt(...) (Opt(__VA_ARGS__))
#define _extract_Rep(...) (Rep(__VA_ARGS__))
#define _extract_Is(...) (Is(__VA_ARGS__))

#define GET_FIRST(a, ...) a
#define GET_EXCEPT_FIRST_IMPL(a, ...) __VA_ARGS__
#define GET_EXCEPT_FIRST(...) GET_EXCEPT_FIRST_IMPL(__VA_ARGS__)
#define EXTRACT(...) __VA_ARGS__

#define DO_MATCH_DROP_IMPL_IMPL(...) DEFER(CONCAT_ID)()(_match_, EXTRACT __VA_ARGS__)
#define DO_MATCH_DROP_IMPL(...) DO_MATCH_DROP_IMPL_IMPL(DEFER(GET_FIRST_ID)()(__VA_ARGS__))
#define DO_MATCH_DROP(...) DO_MATCH_DROP_IMPL(DEFER(CONCAT_ID)() (_extract_, __VA_ARGS__))

# define EMPTY(...)
# define DEFER(...) __VA_ARGS__ EMPTY()

#define CONCAT_ID() CONCAT
#define DEFER_CONCAT_ID() DEFER(CONCAT_ID)()
#define DO_MATCH_DROP_ID() DO_MATCH_DROP
#define GET_EXCEPT_FIRST_ID() GET_EXCEPT_FIRST
#define GET_FIRST_ID() GET_FIRST


// #define _match_Seq(...) ({ char *local = it; char *local_it = DEFER(DO_MATCH_DROP_ID)()(__VA_ARGS__);  if (!local_it) { goto ret; } local_it = DEFER(CONCAT_ID)() (_match_, DEFER(GET_EXCEPT_FIRST_ID)()(DEFER(CONCAT_ID)() (_drop_, __VA_ARGS__))); ret:; local_it; })
#define _match_Seq(...) ({ \
    char *local_it = it; \
    if ((it = DEFER(DO_MATCH_DROP_ID)()(__VA_ARGS__))) { \
        local_it = DEFER(CONCAT_ID)() (_match_, DEFER(GET_EXCEPT_FIRST_ID)()(DEFER(CONCAT_ID)() (_drop_, __VA_ARGS__))); \
    } else { \
        local_it = NULL; \
    } \
    local_it; \
})

#define _match_Alt(...) ({ \
    char *local_it = it; \
    if (it = DEFER(DO_MATCH_DROP_ID)()(__VA_ARGS__)) { \
        local_it = it; \
    } else { \
        it = local_it; \
        local_it = DEFER(CONCAT_ID)() (_match_, DEFER(GET_EXCEPT_FIRST_ID)()(DEFER(CONCAT_ID)() (_drop_, __VA_ARGS__))); \
    } \
    local_it; \
})

#define _match_Opt(...) ({ \
    char *local_it = it; \
    if (it = DEFER(DO_MATCH_DROP_ID)()(__VA_ARGS__)) { \
        local_it = it; \
    } else { \
        local_it = NULL; \
    } \
    local_it; \
})

#define _match_Rep(...) ({ \
    char *local_it = it; \
    while (it = DEFER(DO_MATCH_DROP_ID)()(__VA_ARGS__)) { \
        local_it = it; \
    } \
    local_it; \
})
#define _match_Is(...) match_is(#__VA_ARGS__, it)

#define REGEXP(name, ...) EVAL(char *name(char *str) { char *it = str; return DEFER(CONCAT_ID)()(_match_, __VA_ARGS__); })

REGEXP(test, Seq(Alt(Is(a), Is(b)), Alt(Is(c), Is(d))))
REGEXP(test1, Seq(Rep(Alt(Is(a), Is(b))), Alt(Is(c), Is(d))))


int main(void) {
    printf("%s\n", STR(REGEXP(test, Seq(Alt(Is(a), Is(b)), Alt(Is(c), Is(d))))));
    printf("%s\n", test("ac") ? "true" : "false"); // true
    printf("%s\n", test("ad") ? "true" : "false"); // true
    printf("%s\n", test("bc") ? "true" : "false"); // true
    printf("%s\n", test("bd") ? "true" : "false"); // true
    printf("%s\n", test("a") ? "true" : "false");  // false
    printf("%s\n", test("zc") ? "true" : "false"); // false

    printf("%s\n", STR(REGEXP(test1, Seq(Rep(Alt(Is(a), Is(b))), Alt(Is(c), Is(d))))));
    printf("%s\n", test1("abbbaaac") ? "true" : "false"); // true
    printf("%s\n", test1("abbbaaad") ? "true" : "false"); // true
    printf("%s\n", test1("ad") ? "true" : "false"); // true
    printf("%s\n", test1("ac") ? "true" : "false"); // true
    printf("%s\n", test1("bd") ? "true" : "false"); // true
    printf("%s\n", test1("bc") ? "true" : "false"); // true
    printf("%s\n", test1("d") ? "true" : "false"); // true
    printf("%s\n", test1("a") ? "true" : "false"); // false

}
