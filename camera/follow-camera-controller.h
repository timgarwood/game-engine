#ifndef _FOLLOW_CAMERA_CONTROLLER_H
#define _FOLLOW_CAMERA_CONTROLLER_H

#include "engine-api.h"

class GameObjectIF;

class FollowCameraController
{
public:
    static FollowCameraController *Instance();
    void SetTarget(GameObjectIF *target);
    FrameCallbackResult NextFrame();

private:
    FollowCameraController();
    static FollowCameraController *instance;
    GameObjectIF *m_target;
};

#endif