#ifndef _VEHICLE_CONTROLLER_H
#define _VEHICLE_CONTROLLER_H

#include "engine.h"
#include "btBulletDynamicsCommon.h"

class GameObjectIF;

class VehicleController
{
public:
    static VehicleController *Instance();
    void SetTarget(GameObjectIF *target);
    void KeyDown(char key);
    void KeyUp(char key);
    FrameCallbackResult NextFrame();

private:
    VehicleController();
    static VehicleController *instance;
    GameObjectIF *m_target;
    float m_throttle;
    float m_steering;
    bool m_brake;
    btVector3 m_lastSteeringImpulse;
    btVector3 m_lastCentralImpulse;

    void ClampRotation(btRigidBody *rb);

    // Vehicle
    btRaycastVehicle *m_vehicle;
    bool m_vehicleInitialized;
    void InitVehicle();
};

#endif
