#ifndef _BULLET_PHYSICS_ENGINE_H
#define _BULLET_PHYSICS_ENGINE_H

#include "engine.h"

class btDefaultCollisionConfiguration;
class btCollisionDispatcher;
class btBroadphaseInterface;
class btSequentialImpulseConstraintSolver;
class btDiscreteDynamicsWorld;
class GameObjectIF;
class btRaycastVehicle;

class BulletPhysicsEngine
{
public:
    void Init();
    void Teardown();
    void AddGameObject(GameObjectIF *gameObject);
    FrameCallbackResult NextFrame();
    static BulletPhysicsEngine *Instance();

    // Vehicle support
    void AddVehicle(btRaycastVehicle *vehicle);
    btRaycastVehicle *GetVehicle();
    btDiscreteDynamicsWorld *GetWorld();

private:
    BulletPhysicsEngine();
    static BulletPhysicsEngine *instance;

    btDefaultCollisionConfiguration *collisionConfiguration;
    btCollisionDispatcher *dispatcher;
    btBroadphaseInterface *overlappingPairCache;
    btSequentialImpulseConstraintSolver *solver;
    btDiscreteDynamicsWorld *dynamicsWorld;

    btRaycastVehicle *m_vehicle;
};

#endif