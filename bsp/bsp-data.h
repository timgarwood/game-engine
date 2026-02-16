#ifndef _BSP_DATA_H
#define _BSP_DATA_H

#include <vector>

typedef struct
{
    double x;
    double y;
} Vertex2D;

typedef struct
{
    Vertex2D v1;
    Vertex2D v2;
} Vector2D;

typedef struct
{
    Vector2D vector;
    Vector2D normal;
} Line2D;