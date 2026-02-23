#include "vehicle-controller.h"
#include "sdl-event-dispatcher.h"
#include "game-object-if.h"
#include "engine-api.h"
#include "btBulletDynamicsCommon.h"
#include <algorithm>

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
    if (m_target == NULL)
    {
        return CONTINUE;
    }

    btRigidBody *rb = m_target->GetRigidBody();
    if (rb == NULL)
    {
        return CONTINUE;
    }

    // parameters
    const float MAX_SPEED = 30.0f; // m/s
    const float MAX_REVERSE = 4.0f;
    const float STEER_RATE = 3.5f;   // angular velocity factor
    const float BRAKE_FACTOR = 0.8f; // velocity scaling when braking

    // get forward vector
    Vector3f fwd = m_target->GetForward();
    fwd.Normalize();

    btVector3 forward(fwd.x, fwd.y, fwd.z);

    btVector3 vel = rb->getLinearVelocity();
    float currSpeed = vel.dot(forward);

    float desiredSpeed = 0.0f;
    if (m_throttle > 0.0f)
    {
        desiredSpeed = m_throttle * MAX_SPEED;
    }
    else if (m_throttle < 0.0f)
    {
        desiredSpeed = m_throttle * MAX_REVERSE;
    }

    float invMass = rb->getInvMass();
    float mass = (invMass > 0.0f) ? (1.0f / invMass) : 0.0f;

    if (m_steering > 0.001f || m_steering < -0.001f)
    {
        // apply a lateral impulse opposite to the velocity to simulate friction and prevent sliding
        btVector3 latVel = vel - forward * currSpeed;
        btVector3 latImpulse = -latVel * mass;
        rb->applyCentralImpulse(latImpulse);
    }
    // m_lastSteeringImpulse.length() > 0.001f)
    // {
    // counteract last frame's steering impulse to prevent it from accumulating
    //     rb->applyTorqueImpulse(-m_lastSteeringImpulse * 0.5f);
    // }

    // steering: apply a yaw impulse proportional to steering and current forward speed
    float speedFactor = min((float)fabs(currSpeed) / MAX_SPEED, 1.0f);
    float desiredYawVel = m_steering * STEER_RATE * speedFactor;
    btVector3 angVel = rb->getAngularVelocity();
    float yawError = desiredYawVel - angVel.getY();
    btVector3 torqueImpulse(0, yawError * mass * 0.02f, 0);
    rb->applyTorqueImpulse(torqueImpulse);
    m_lastSteeringImpulse = torqueImpulse;

    // apply impulse to reach desired forward speed (simple P-control)
    float speedError = desiredSpeed - currSpeed;
    btVector3 impulse = forward * (speedError * mass * 0.1f);
    rb->applyCentralImpulse(impulse);
    m_lastCentralImpulse = impulse;

    // braking: damp linear velocity when braking
    if (m_brake)
    {
        btVector3 newVel = rb->getLinearVelocity() * BRAKE_FACTOR;
        rb->setLinearVelocity(newVel);
    }

    // ClampRotation(rb);

    return CONTINUE;
}
