// Central location for macro definitions that should be useful everywhere.

#define min(a, b) (b) < (a) ? (b) : (a)
#define max(a, b) (b) > (a) ? (b) : (a)
#define clamp(x, low, high) \
    (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
