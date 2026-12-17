// Driver for func_select.s / pstring.s (added for this repository).
// Reads two strings, then an option (31, 33, 34 or 37) and calls run_func.
#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned char len;
    char str[255];
} Pstring;

void run_func(long option, Pstring *first, Pstring *second);

static int read_pstring(Pstring *p) {
    memset(p, 0, sizeof(*p));
    if (scanf("%254s", p->str) != 1)
        return 0;
    p->len = (unsigned char)strlen(p->str);
    return 1;
}

int main(void) {
    Pstring first, second;
    long option;
    if (!read_pstring(&first) || !read_pstring(&second) || scanf("%ld", &option) != 1) {
        fprintf(stderr, "expected: <string> <string> <option> [i j]\n");
        return 1;
    }
    run_func(option, &first, &second);
    return 0;
}
