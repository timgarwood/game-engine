#include "camera.h"
#include "vector.h"

CameraIF *Camera::s_instance = NULL;

Camera::Camera()
{
    m_up = Vector3f(0, 1, 0);
    m_position = Vector3f(0, 0, 0);
    m_angleX = 270;
    m_angleY = 0;
    m_lookAtSet = false;
}

CameraIF *Camera::Instance()
{
    if (s_instance == NULL)
    {
        s_instance = new Camera();
    }

    return s_instance;
}

void Camera::RotateX(float degrees)
{
    m_angleX += degrees;
    UpdateUVN();
}

void Camera::RotateY(float degrees)
{
    m_angleY += degrees;
    UpdateUVN();
}

void Camera::SetXRotation(float degrees)
{
    m_angleX = degrees;
}

void Camera::SetYRotation(float degrees)
{
    m_angleY = degrees;
}

void Camera::MoveForward(float mult)
{
    m_position = m_position + (m_lookAt * mult);
}

void Camera::MoveBackward(float mult)
{
    m_position = m_position - (m_lookAt * mult);
}

void Camera::MoveRight(float mult)
{
    Vector3f moveAlong = m_lookAt;
    moveAlong.Rotate(270, m_up);
    moveAlong.Normalize();

    m_position = m_position - (moveAlong * mult);
}

void Camera::MoveLeft(float mult)
{
    Vector3f moveAlong = m_lookAt;
    moveAlong.Rotate(270, m_up);
    moveAlong.Normalize();

    m_position = m_position + (moveAlong * mult);
}

void Camera::SetPosition(Vector3f position)
{
    m_position = position;
}

void Camera::SetForward(Vector3f target)
{
    m_lookAt = target;
}

void Camera::SetUp(Vector3f up)
{
    m_up = up;
}

Vector3f Camera::GetPosition()
{
    return m_position;
}

Matrix4f Camera::GetMatrix()
{
    float fov = 65.0f * 3.14159 / 180.0f;
    float aspect_ratio = 480.0 / 640.0;

    // these get mapped into the -1 to 1 range
    // the rasterizer then controls which z values are visible
    float zfar = 1000.0;
    float znear = 1.0;

    float a = -1 - ((2 * zfar * znear) / (znear - zfar));
    float b = (2 * znear * zfar) / (znear - zfar);

    Matrix4f perspectiveProjection = Matrix4f(1.0f / tanf(fov / 2.0f), 0, 0, 0,
                                              0, 1 / (tanf(fov / 2.0f) * aspect_ratio), 0, 0,
                                              0, 0, a, b,
                                              0, 0, 1, 0);

    Matrix4f translation(1, 0, 0, 0,
                         0, 1, 0, 0,
                         0, 0, 1, 0,
                         0, 0, 0, 1);

    Matrix4f cameraTransformation;
    cameraTransformation.InitCameraTransform(m_position, m_lookAt, m_up);

    return perspectiveProjection * cameraTransformation * translation;
}

void Camera::UpdateUVN()
{
    Vector3f Yaxis(0.0f, 1.0f, 0.0f);

    // Rotate the view vector by the horizontal angle around the vertical axis
    Vector3f View(1.0f, 0.0f, 0.0f);
    View.Rotate(m_angleX, Yaxis);
    View.Normalize();

    // Rotate the view vector by the vertical angle around the horizontal axis
    Vector3f U = Yaxis.Cross(View);
    U.Normalize();
    View.Rotate(m_angleY, U);

    View.Normalize();

    m_lookAt = View;

    m_up = m_lookAt.Cross(U);
    m_up.Normalize();
}