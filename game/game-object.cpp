#include "game-object.h"
#include <cassert>
#include "btBulletDynamicsCommon.h"
#include <cmath>

using namespace std;

GameObject::GameObject(btCollisionShape *collisionShape)
{
    m_collisionShape = collisionShape;
    m_rigidBody = NULL;
    m_color = Vector3f(1, 1, 1);
    m_startRotation = Vector3f(0, 0, 0);
    m_name = string();
}

void GameObject::SetName(const string &name)
{
    m_name = name;
}

string GameObject::GetName()
{
    return m_name;
}

const vector<Vector3f> &GameObject::GetVertices()
{
    return m_vertices;
}

const vector<int> &GameObject::GetIndices()
{
    return m_indices;
}

void GameObject::SetMass(float mass)
{
    m_mass = mass;
}

void GameObject::SetStartPosition(Vector3f startPosition)
{
    m_startOffset.SetIdentity();
    m_startOffset.matrix[0][3] = -startPosition.x;
    m_startOffset.matrix[1][3] = -startPosition.y;
    m_startOffset.matrix[2][3] = -startPosition.z;
    m_startPosition = startPosition;
}

void GameObject::SetStartRotation(float angleX, float angleY, float angleZ)
{
    m_startRotation.x = angleX;
    m_startRotation.y = angleY;
    m_startRotation.z = angleZ;
}

const Matrix4f &GameObject::GetStartOffset()
{
    return m_startOffset;
}

Vector3f GameObject::GetPosition()
{
    btTransform bulletTransform;
    m_rigidBody->getMotionState()->getWorldTransform(bulletTransform);

    return Vector3f(bulletTransform.getOrigin()[0],
                    bulletTransform.getOrigin()[1],
                    bulletTransform.getOrigin()[2]);
}

Vector3f GameObject::GetForward()
{
    Vector3f forward;
    btTransform bulletTransform;
    m_rigidBody->getMotionState()->getWorldTransform(bulletTransform);

    // transform a vector pointing at +z to get the new forward direction
    btVector3 vec = bulletTransform(btVector3(0, 0, 1));
    btVector3 origin = bulletTransform.getOrigin();

    // applying the operator() function on bulletTransform adds in the origin
    // but we just want the direction vector, so subtract tte origin
    forward.x = vec[0] - origin[0];
    forward.y = vec[1] - origin[1];
    forward.z = vec[2] - origin[2];

    return forward;
}

Vector3f GameObject::GetUp()
{
    Vector3f up;
    btTransform bulletTransform;
    m_rigidBody->getMotionState()->getWorldTransform(bulletTransform);

    // transform a vector pointing at +y to get the new up direction
    btVector3 vec = bulletTransform(btVector3(0, 1, 0));
    btVector3 origin = bulletTransform.getOrigin();

    // applying the operator() function on bulletTransform adds in the origin
    // but we just want the direction vector, so subtract tte origin
    up.x = vec[0] - origin[0];
    up.y = vec[1] - origin[1];
    up.z = vec[2] - origin[2];

    return up;
}

Vector3f GameObject::GetRight()
{
    Vector3f right;
    btTransform bulletTransform;
    m_rigidBody->getMotionState()->getWorldTransform(bulletTransform);

    // transform a vector pointing at +x to get the new right direction
    btVector3 vec = bulletTransform(btVector3(1, 0, 0));
    btVector3 origin = bulletTransform.getOrigin();

    // applying the operator() function on bulletTransform adds in the origin
    // but we just want the direction vector, so subtract tte origin
    right.x = vec[0] - origin[0];
    right.y = vec[1] - origin[1];
    right.z = vec[2] - origin[2];

    return right;
}
Matrix4f GameObject::GetRotation()
{
    btTransform bulletTransform;
    m_rigidBody->getMotionState()->getWorldTransform(bulletTransform);

    Matrix4f ret;
    auto basis = bulletTransform.getBasis();

    ret.Set(&basis);

    return ret;
}

void GameObject::BuildRigidBody()
{
    btTransform startTransform;
    startTransform.setIdentity();
    startTransform.setOrigin(btVector3(m_startPosition.x, m_startPosition.y, m_startPosition.z));

    btQuaternion quat;
    // setEuler takes y,x,z in that order
    quat.setEuler(m_startRotation.y, m_startRotation.x, m_startRotation.z);
    startTransform.setRotation(quat);

    // rigidbody is dynamic if and only if mass is non zero, otherwise static
    bool isDynamic = (m_mass != 0.f);

    btScalar mass(m_mass);

    btVector3 localInertia(0, 0, 0);
    if (isDynamic)
        m_collisionShape->calculateLocalInertia(mass, localInertia);

    // using motionstate is optional, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState *myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, m_collisionShape, localInertia);
    rbInfo.m_friction = 0.1f;
    m_rigidBody = new btRigidBody(rbInfo);
}

btRigidBody *GameObject::GetRigidBody()
{
    assert(m_rigidBody != NULL);
    return m_rigidBody;
}

bool GameObject::IsCollidable()
{
    return m_collisionShape != NULL && m_rigidBody != NULL;
}

Vector3f GameObject::GetColor()
{
    return m_color;
}

void GameObject::SetColor(Vector3f color)
{
    m_color = color;
}

void GameObject::ApplyForce(Vector3f force)
{
    btVector3 vec;
    vec[0] = force.x;
    vec[1] = force.y;
    vec[2] = force.z;
    m_rigidBody->applyCentralImpulse(vec);
}