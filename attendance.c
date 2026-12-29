/* attendance-guard: how many classes can you miss, or must you attend? */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_CLASSES 100000L

static int parse(const char *s, long *out)
{
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno || end == s || *end != '\0' || v < 0 || v > MAX_CLASSES)
        return 0;
    *out = v;
    return 1;
}

int main(int argc, char **argv)
{
    long attended, total, target = 75;

    if (argc < 3 || argc > 4 ||
        !parse(argv[1], &attended) || !parse(argv[2], &total) ||
        (argc == 4 && !parse(argv[3], &target)) ||
        total == 0 || attended > total || target < 1 || target > 100) {
        fprintf(stderr, "usage: %s ATTENDED TOTAL [TARGET%%]\n", argv[0]);
        return 1;
    }

    printf("Attendance: %.2f%% (target %ld%%)\n",
           100.0 * attended / total, target);

    /* integer maths only, so exactly 75% is never lost to rounding */
    if (attended * 100 >= target * total) {
        long skip = attended * 100 / target - total;
        printf("You can miss the next %ld class(es).\n", skip);
    } else if (target == 100) {
        printf("100%% can no longer be reached.\n");
    } else {
        long gap = target * total - attended * 100;
        long need = (gap + (100 - target) - 1) / (100 - target);
        printf("Attend the next %ld class(es) in a row.\n", need);
    }
    return 0;
}
