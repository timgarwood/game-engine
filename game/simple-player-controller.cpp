#include "simple-player-controller.h"
#include "sdl-event-dispatcher.h"
#include "vector.h"
#include "game-object-if.h"

SimplePlayerController *SimplePlayerController::instance = NULL;

static void simple_player_controller_key_down(char key)
{
    SimplePlayerController::Instance()->KeyDown(key);
}

SimplePlayerController::SimplePlayerController()
{
    SDLEventDispatcher::Instance()->RegisterForKeyDown(simple_player_controller_key_down);
}

SimplePlayerController *SimplePlayerController::Instance()
{
    if (instance == NULL)
    {
        instance = new SimplePlayerController();
    }

    return instance;
}

void SimplePlayerController::SetTarget(GameObjectIF *target)
{
    m_target = target;
}

void SimplePlayerController::KeyDown(char key)
{
    if (m_target == NULL)
        return;

    if (key == 'w')
    {
        Vector3f direction = m_target->GetForward();
        direction.Normalize();
        Vector3f force = direction * 20;
        m_target->ApplyForce(force);
    }
    else if (key == 's')
    {
        Vector3f direction = m_target->GetForward();
        direction.Normalize();
        direction = direction * -1;
        Vector3f force = direction * 20;
        m_target->ApplyForce(force);
    }
    else if (key == 'a')
    {
        Vector3f direction = m_target->GetRight();
        direction.Normalize();
        direction = direction * -1;
        Vector3f force = direction * 20;
        m_target->ApplyForce(force);
    }
    else if (key == 'd')
    {
        Vector3f direction = m_target->GetRight();
        direction.Normalize();
        Vector3f force = direction * 20;
        m_target->ApplyForce(force);
    }
}