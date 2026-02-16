#include "follow-camera-controller.h"
#include "game-object-if.h"
#include "vector.h"
#include "camera.h"
#include "engine-api.h"

FollowCameraController *FollowCameraController::instance = NULL;

static FrameCallbackResult follow_camera_controller_next_frame()
{
    return FollowCameraController::Instance()->NextFrame();
}

FollowCameraController *FollowCameraController::Instance()
{
    if (instance == NULL)
    {
        instance = new FollowCameraController();
    }

    return instance;
}

void FollowCameraController::SetTarget(GameObjectIF *target)
{
    m_target = target;
}

FrameCallbackResult FollowCameraController::NextFrame()
{
    if (m_target != NULL)
    {
        Vector3f cameraPosition = m_target->GetPosition();
        Vector3f forward = m_target->GetForward();
        Vector3f up = m_target->GetUp();
        forward.Normalize();
        up.Normalize();

        cameraPosition = cameraPosition - (forward * 7);
        cameraPosition = cameraPosition + (up * 2);

        Camera::Instance()->SetPosition(cameraPosition);
        Camera::Instance()->SetForward(forward);
        Camera::Instance()->SetUp(up);
    }

    return CONTINUE;
}

FollowCameraController::FollowCameraController() : m_target(NULL)
{
    engine_register_frame_callback(follow_camera_controller_next_frame);
}