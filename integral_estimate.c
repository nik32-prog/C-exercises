#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define POINTS 10000000
#define START_X -3
#define END_X    6
#define POWER    3

typedef struct {
  double x;
  double y;
} vec2;


static inline vec2 getRandPnt(void) {
  vec2 tmp;
  double r1 = (double)rand() / (double)RAND_MAX;
  double r2 = (double)rand() / (double)RAND_MAX;
  tmp.x = r1;
  tmp.y = r2;
  return tmp;
}

static inline double power(double x, int power) {
  double tmp = 1;
  for(int i = 1; i < power; i++) {
    tmp *= x;
  }
  return tmp;
}

// we need the below, so it will return true when below, and false when above (and true on the line)
static inline bool above_below(vec2 p) {
  if (p.y <= power(p.x, POWER)) {
    return true;
  } else {
    return false;
  }
}

double calc_integral(int x) {
  srand(time(0));
  unsigned long int inside = 0;
  for(unsigned long int i = 0; i < POINTS; i++) {
    vec2 pnt = getRandPnt();
    pnt.x *= x;
    pnt.y *= x * x;
    if (above_below(pnt)) {
      inside++;
    }
  }
  double result = (double)inside * (double)(x * x * x) / (double)POINTS;
  return result;
}

static inline int iabs(int x) {
  if (x >= 0) {
    return x;
  } else {
    return -1 * x;
  }
}

static inline int sign(int x) {
  if (x >= 0) {
    return 1;
  } else {
    return -1;
  }
}

static inline int imin(int x, int y) {
  return x > y ? y : x;
}

static inline int imax(int x, int y) {
  return x > y ? x : y;
}

int main(void) {
  int startx = imin(START_X, END_X);
  int endx   = imax(START_X, END_X);
  int start_x = iabs(startx);
  int end_x   = iabs(endx  );
  double result = sign(-1 * startx) * calc_integral(start_x) + sign(endx) * calc_integral(end_x);
  printf("result: %f\n", result);
  return 0;
}
