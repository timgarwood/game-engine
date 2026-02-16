#ifndef _GAME_WORLD_IF_H
#define _GAME_WORLD_IF_H

#include <vector>
#include <string>

class GameObjectIF;

class GameWorldIF
{
public:
    virtual void AddObject(GameObjectIF *object) = 0;
    virtual void RemoveObject(GameObjectIF *object) = 0;

    virtual std::vector<GameObjectIF *> GetObjects() = 0;

    virtual GameObjectIF *GetObjectByName(const std::string &name) = 0;
};

#endif