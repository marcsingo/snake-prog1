#ifndef POINT_H_INCLUDED
#define POINT_H_INCLUDED

typedef struct Point {
	int x, y;
} Point;

Point point_add(Point a, Point b);

#endif // POINT_H_INCLUDED
