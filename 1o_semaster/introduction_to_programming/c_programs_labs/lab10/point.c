#include <stdio.h>
#include <stdlib.h>

struct point {
    double x;
    double y;

};

struct point middle (struct point a, struct point b) {
    struct point res;
    res.x = (a.x + b.x) / 2;
    res.y = (a.y + b.y) / 2;
    return res;
}

int main () {
    struct point a, b;
    a.x = 1.0;
    a.y = 2.0;
    b.x = 2.0;
    b.y = 1.0;
    struct point m = middle (a, b);
    printf("m.x = %.2f , m.y = %.2f\n", m.x, m.y); 
    return 0;
}