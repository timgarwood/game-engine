#include "vehicle-controller.h"
#include "sdl-event-dispatcher.h"
#include "game-object-if.h"
#include "engine-api.h"
#include "btBulletDynamicsCommon.h"
#include <algorithm>
#include "bullet-physics-engine.h"

using namespace std;

VehicleController *VehicleController::instance = NULL;

static void vehicle_controller_key_down(char key)
{
    VehicleController::Instance()->KeyDown(key);
}

static void vehicle_controller_key_up(char key)
{
    VehicleController::Instance()->KeyUp(key);
}

static FrameCallbackResult vehicle_controller_frame()
{
    return VehicleController::Instance()->NextFrame();
}

VehicleController::VehicleController()
{
    m_target = NULL;
    m_throttle = 0.0f;
    m_steering = 0.0f;
    m_brake = false;
    m_lastSteeringImpulse = btVector3(0, 0, 0);

    m_vehicle = nullptr;
    m_vehicleInitialized = false;

    SDLEventDispatcher::Instance()->RegisterForKeyDown(vehicle_controller_key_down);
    SDLEventDispatcher::Instance()->RegisterForKeyUp(vehicle_controller_key_up);
    engine_register_frame_callback(vehicle_controller_frame);
}

VehicleController *VehicleController::Instance()
{
    if (instance == NULL)
    {
        instance = new VehicleController();
    }

    return instance;
}

void VehicleController::SetTarget(GameObjectIF *target)
{
    m_target = target;

    InitVehicle();
}
void VehicleController::InitVehicle()
{
    if (m_vehicleInitialized || m_target == nullptr)
        return;

    btRigidBody *chassis = m_target->GetRigidBody();
    btDiscreteDynamicsWorld *world = BulletPhysicsEngine::Instance()->GetWorld();

    // Vehicle tuning
    btRaycastVehicle::btVehicleTuning tuning;

    /*
    tuning.m_suspensionStiffness = 20.0f;
    tuning.m_suspensionCompression = 4.0f;
    tuning.m_suspensionDamping = 2.3f;
    tuning.m_maxSuspensionTravelCm = 500.0f;
    tuning.m_maxSuspensionForce = 6000.0f;
    tuning.m_frictionSlip = 10.5f;
    */

    btVehicleRaycaster *raycaster = new btDefaultVehicleRaycaster(world);
    m_vehicle = new btRaycastVehicle(tuning, chassis, raycaster);
    // world->addVehicle(m_vehicle);
    BulletPhysicsEngine::Instance()->AddVehicle(m_vehicle);

    // Set coordinate system (Y up, X right, Z forward)
    m_vehicle->setCoordinateSystem(0, 1, 2);

    // Add 4 wheels (simple box car)
    btVector3 wheelDirectionCS0(0, -1, 0); // down
    btVector3 wheelAxleCS(1, 0, 0);        // right
    float suspensionRestLength = 0.6f;
    float wheelRadius = 0.5f;

    // Chassis dimensions
    btTransform chassisTrans = chassis->getWorldTransform();
    btVector3 chassisPos = chassisTrans.getOrigin();
    float width = 1.0f, height = 0.5f, length = 2.0f;

    // Front left
    m_vehicle->addWheel(
        chassisPos + btVector3(-width, -height, length),
        wheelDirectionCS0, wheelAxleCS, suspensionRestLength, wheelRadius, tuning, true);
    // Front right
    m_vehicle->addWheel(
        chassisPos + btVector3(width, -height, length),
        wheelDirectionCS0, wheelAxleCS, suspensionRestLength, wheelRadius, tuning, true);
    // Rear left
    m_vehicle->addWheel(
        chassisPos + btVector3(-width, -height, -length),
        wheelDirectionCS0, wheelAxleCS, suspensionRestLength, wheelRadius, tuning, false);
    // Rear right
    m_vehicle->addWheel(
        chassisPos + btVector3(width, -height, -length),
        wheelDirectionCS0, wheelAxleCS, suspensionRestLength, wheelRadius, tuning, false);

    m_vehicleInitialized = true;
}

void VehicleController::KeyDown(char key)
{
    if (key == 'w')
    {
        m_throttle = 1.0f;
        m_brake = false;
    }
    else if (key == 's')
    {
        // brake when pressing s; if already stopped, allow reverse
        m_throttle = -0.5f;
        m_brake = true;
    }
    else if (key == 'a')
    {
        m_steering = -1.0f;
    }
    else if (key == 'd')
    {
        m_steering = 1.0f;
    }
}

void VehicleController::KeyUp(char key)
{
    if (key == 'w')
    {
        m_throttle = 0.0f;
    }
    else if (key == 's')
    {
        m_throttle = 0.0f;
        m_brake = false;
    }
    else if (key == 'a' || key == 'd')
    {
        m_steering = 0.0f;
    }
}

void VehicleController::ClampRotation(btRigidBody *rb)
{
    // clamp pitch & roll to ±30 degrees to prevent excessive tipping
    btTransform trans;
    if (rb->getMotionState())
        rb->getMotionState()->getWorldTransform(trans);
    else
        trans = rb->getCenterOfMassTransform();

    btMatrix3x3 basis = trans.getBasis();
    btScalar yaw, pitch, roll;
    basis.getEulerZYX(yaw, pitch, roll); // yaw(Z), pitch(Y), roll(X)

    const btScalar MAX_ANGLE = SIMD_PI / 6.0f; // 30 degrees
    bool changed = false;
    if (yaw > MAX_ANGLE)
    {
        yaw = MAX_ANGLE;
        changed = true;
    }
    if (yaw < -MAX_ANGLE)
    {
        yaw = -MAX_ANGLE;
        changed = true;
    }
    if (roll > MAX_ANGLE)
    {
        roll = MAX_ANGLE;
        changed = true;
    }
    if (roll < -MAX_ANGLE)
    {
        roll = -MAX_ANGLE;
        changed = true;
    }

    if (changed)
    {
        btMatrix3x3 newBasis;
        newBasis.setEulerZYX(yaw, pitch, roll);
        trans.setBasis(newBasis);
        rb->setCenterOfMassTransform(trans);
        if (rb->getMotionState())
            rb->getMotionState()->setWorldTransform(trans);

        // reduce angular velocity around body X (roll) and Y (pitch) so it doesn't immediately exceed limits again
        btVector3 ang = rb->getAngularVelocity();
        btVector3 localAng = basis.transpose() * ang; // convert to body-local
        localAng.setX(0);
        localAng.setY(0);
        btVector3 newAng = basis * localAng;
        rb->setAngularVelocity(newAng);
    }
}

// Frame update: simple vehicle-like behaviour by adjusting velocities
FrameCallbackResult VehicleController::NextFrame()
{
    if (!m_vehicleInitialized || m_vehicle == nullptr)
        return CONTINUE;

    // Vehicle control
    const float ENGINE_FORCE = 1500.0f;
    const float BRAKE_FORCE = 100.0f;
    const float STEERING_CLAMP = 0.4f;

    // Apply engine force and brake to all wheels
    for (int i = 0; i < m_vehicle->getNumWheels(); ++i)
    {
        if (m_brake)
            m_vehicle->setBrake(BRAKE_FORCE, i);
        else
            m_vehicle->setBrake(0.0f, i);

        // Rear wheels: apply engine force
        if (!m_vehicle->getWheelInfo(i).m_bIsFrontWheel)
        {
            float force = m_throttle * ENGINE_FORCE;
            m_vehicle->applyEngineForce(force, i);
        }
        else
        {
            m_vehicle->applyEngineForce(0.0f, i);
        }
    }

    // Steering: apply to front wheels
    float steering = m_steering * STEERING_CLAMP;
    for (int i = 0; i < m_vehicle->getNumWheels(); ++i)
    {
        if (m_vehicle->getWheelInfo(i).m_bIsFrontWheel)
            m_vehicle->setSteeringValue(steering, i);
    }

    return CONTINUE;
}
