#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define POINTS_TO_SIMULATE 100000000
#define PNT_RANGE          1000


typedef struct {
  int x;
  int y;
} vec2;

typedef struct {
  vec2 p1;
  vec2 p2;
  vec2 p3;
} tri;

typedef struct {
  vec2 tl;
  vec2 br;
} aabb;

aabb getAABB(tri t) {
  aabb retval;
  retval.tl = retval.br = t.p1;
  if (t.p2.x > retval.br.x) {
    retval.br.x = t.p2.x;
  } else if (t.p2.x < retval.tl.x) {
    retval.tl.x = t.p2.x;
  }
  if (t.p2.y < retval.br.y) {
    retval.br.y = t.p2.y;
  } else if (t.p2.y > retval.tl.y) {
    retval.tl.y = t.p2.y;
  }

  
  if (t.p3.x > retval.br.x) {
    retval.br.x = t.p3.x;
  } else if (t.p3.x < retval.tl.x) {
    retval.tl.x = t.p3.x;
  }
  if (t.p3.y < retval.br.y) {
    retval.br.y = t.p3.y;
  } else if (t.p3.y > retval.tl.y) {
    retval.tl.y = t.p3.y;
  }
  return retval;
}

static inline bool checkAABB(aabb a, vec2 v) {
  return v.x > a.tl.x && v.x < a.br.x && v.y > a.br.y && v.y < a.tl.y;
}

vec2 getRandPnt(void) {
  vec2 tmp;
  double r1 = (double)rand() / (double)RAND_MAX;
  double r2 = (double)rand() / (double)RAND_MAX;
  tmp.x = floor(r1 * PNT_RANGE * 2 - PNT_RANGE);
  tmp.y = floor(r2 * PNT_RANGE * 2 - PNT_RANGE);
  return tmp;
}

int sign(vec2 p, vec2 p1, vec2 p2) {
  return (p2.y - p1.y) * (p.x - p1.x) + (p1.y - p.y) * (p2.x - p1.x);
}

bool checkPointInTri(vec2 p, tri t) {
  int z1 = sign(p, t.p1, t.p2);
  int z2 = sign(p, t.p2, t.p3);
  int z3 = sign(p, t.p3, t.p1);
  int retval1 = z1 < 0 ? -1 : 1;
  int retval2 = z2 < 0 ? -1 : 1;
  int retval3 = z3 < 0 ? -1 : 1;
  return retval1 == retval2 && retval2 == retval3;
}

int main(void) {
  srand(time(0));
  int inside = 0, outside = 0;
  tri our_tri;
  our_tri.p1 = getRandPnt();
  our_tri.p2 = getRandPnt();
  our_tri.p3 = getRandPnt();
  aabb tri_aabb = getAABB(our_tri);
  vec2 pnt;
  for(unsigned long int i = 0; i < POINTS_TO_SIMULATE; i++) {
    pnt = getRandPnt();
    if (checkAABB(tri_aabb, pnt)) {
      if(checkPointInTri(pnt, our_tri)) {
        // printf("point (%d, %d) is inside the triangle...\n", pnt.x, pnt.y);
        inside++;
      } else {
        // printf("point (%d, %d) is outside the triangle...\n", pnt.x, pnt.y);
        outside++;
      }
    } else {
      outside++;
    }
  }
  printf("%f%% of points were inside the triangle...\n",  ((double)inside  / POINTS_TO_SIMULATE) * 100);
  printf("%f%% of points were outside the triangle...\n", ((double)outside / POINTS_TO_SIMULATE) * 100);
  printf("the triangle was at (%d, %d), (%d, %d), (%d, %d)\n", our_tri.p1.x, our_tri.p1.y, our_tri.p2.x, our_tri.p2.y, our_tri.p3.x, our_tri.p3.y);
  return 0;
}
