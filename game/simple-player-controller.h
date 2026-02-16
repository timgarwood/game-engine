#ifndef _SIMPLE_PLAYER_CONTROLLER_H
#define _SIMPLE_PLAYER_CONTROLLER_H

class GameObjectIF;

class SimplePlayerController
{
public:
    static SimplePlayerController *Instance();
    void KeyDown(char key);
    void SetTarget(GameObjectIF *target);

private:
    SimplePlayerController();
    static SimplePlayerController *instance;
    GameObjectIF *m_target;
};

#endif