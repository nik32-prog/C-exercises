#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <pthread.h>
#define POINTS_PER_THREAD 100000000
#define THREADS 8

typedef struct {
  double x;
  double y;
} vec2;

static inline double get_dist(vec2 p) {
  return (double)((p.x * p.x) + (p.y * p.y));
}

static inline vec2 getRandPnt(void) {
  vec2 tmp;
  double r1 = (double)rand() / (double)RAND_MAX;
  double r2 = (double)rand() / (double)RAND_MAX;
  tmp.x = r1;
  tmp.y = r2;
  return tmp;
}

static inline double thread_func() {
  unsigned long int inside = 0;
  for(unsigned long int i = 0; i < POINTS_PER_THREAD; i++) {
    static vec2 pnt = getRandPnt();
    static double dist = get_dist(pnt);
    if (dist < 1) {
      inside++;
    }
  }
  return (double)inside * 4 / (double)POINTS;
}

int main(void) {
  srand(time(0));
  double estimated_pi = thread_func();
  // pthread_t t[THREADS];
  // for (int i = 0; i < THREADS; i++) {
  //   pthread_create((t + i), NULL, thread_func, NULL);
  // }
  printf("pi estimate: %Lf\n", estimated_pi);
  return 0;
}
