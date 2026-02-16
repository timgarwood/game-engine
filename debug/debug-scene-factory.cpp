#include "debug-scene-factory.h"
#include "debug-scene-parser.h"
#include "debug-scene-data.h"
#include "camera.h"
#include "quad3d.h"
#include "game-world.h"
#include "btBulletDynamicsCommon.h"
#include "bullet-physics-engine.h"

using namespace std;

DebugSceneFactory *DebugSceneFactory::instance = NULL;

DebugSceneFactory::DebugSceneFactory()
{
}

DebugSceneFactory *DebugSceneFactory::Instance()
{
    if (instance == NULL)
    {
        instance = new DebugSceneFactory();
    }

    return instance;
}

void DebugSceneFactory::LoadScene(const string &filename)
{
    DebugSceneParser parser;
    DebugSceneData debugSceneData = parser.LoadDebugSceneData(filename);

    Camera::Instance()->SetPosition(debugSceneData.cameraPosition);
    Camera::Instance()->SetForward(debugSceneData.cameraForward);
    Camera::Instance()->SetUp(debugSceneData.cameraUp);

    auto iter = debugSceneData.gameObjectDebugData.begin();
    for (; iter != debugSceneData.gameObjectDebugData.end(); ++iter)
    {
        btCollisionShape *collisionShape = new btBoxShape(btVector3(iter->width / 2, iter->height / 2, iter->depth / 2));
        auto q3d = new Quad3d(collisionShape, iter->position, iter->width, iter->height, iter->depth, iter->color);
        q3d->SetMass(iter->mass);
        q3d->SetStartRotation(iter->rotation.x, iter->rotation.y, iter->rotation.z);
        q3d->BuildRigidBody();
        q3d->SetName(iter->name);
        GameWorld::Instance()->AddObject(q3d);
        BulletPhysicsEngine::Instance()->AddGameObject(q3d);
        // apply parsed physics properties to the created rigid body
        btRigidBody *rb = q3d->GetRigidBody();
        if (rb != NULL)
        {
            rb->setFriction(iter->friction);
            rb->setRestitution(iter->restitution);
            rb->setDamping(iter->linearDamping, iter->angularDamping);
            rb->setRollingFriction(iter->rollingFriction);
            rb->setSpinningFriction(iter->spinningFriction);
        }
    }
}