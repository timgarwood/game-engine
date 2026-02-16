#ifndef _GAME_OBJECT_DEBUG_DATA_H
#define _GAME_OBJECT_DEBUG_DATA_H

#include "vector.h"
#include "matrix.h"
#include <string>

struct GameObjectDebugData
{
    Vector3f position;

    Vector3f rotation;

    // each debug game object is a Quad3d
    float width;
    float height;
    float depth;

    // physics properties
    float mass;
    bool isDynamic;
    float friction;
    float restitution;
    float linearDamping;
    float angularDamping;
    float rollingFriction;
    float spinningFriction;

    // color
    Vector3f color;

    std::string name;
};

#endif