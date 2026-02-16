#include "debug-scene-parser.h"
#include "file-utils.h"
#include <fstream>
#include "json/json.h"
#include <cassert>
#include <cmath>

using namespace std;

DebugSceneData DebugSceneParser::LoadDebugSceneData(const std::string &filename)
{
    ifstream fileStream(filename.c_str());
    DebugSceneData debugSceneData;
    if (!fileStream.is_open())
    {
        assert(false);
    }

    Json::Value rootNode;

    fileStream >> rootNode;

    Json::Value sceneData = rootNode["sceneData"];
    Json::Value camera = sceneData["camera"];
    Json::Value cameraPos = camera["pos"];
    Json::Value cameraForward = camera["forward"];
    Json::Value cameraUp = camera["up"];
    Json::Value gameObjects = sceneData["gameObjects"];
    debugSceneData.cameraPosition = Vector3f(cameraPos["x"].asFloat(), cameraPos["y"].asFloat(), cameraPos["z"].asFloat());
    debugSceneData.cameraForward = Vector3f(cameraForward["x"].asFloat(), cameraForward["y"].asFloat(), cameraForward["z"].asFloat());
    debugSceneData.cameraUp = Vector3f(cameraUp["x"].asFloat(), cameraUp["y"].asFloat(), cameraUp["z"].asFloat());

    int numGameObjects = int(gameObjects.size());

    for (int i = 0; i < numGameObjects; ++i)
    {
        Json::Value gameObjectNode = gameObjects[i];
        Json::Value gameObjectPosNode = gameObjectNode["pos"];
        Json::Value gameObjectRotNode = gameObjectNode["rot"];
        Json::Value gameObjectColorNode = gameObjectNode["color"];
        Json::Value gameObjectDimNode = gameObjectNode["dim"];
        Json::Value gameObjectPhysNode = gameObjectNode["phy"];
        GameObjectDebugData godd;
        godd.width = gameObjectDimNode["width"].asFloat();
        godd.height = gameObjectDimNode["height"].asFloat();
        godd.depth = gameObjectDimNode["depth"].asFloat();

        godd.rotation = Vector3f(gameObjectRotNode["x"].asFloat(), gameObjectRotNode["y"].asFloat(), gameObjectRotNode["z"].asFloat());
        godd.position = Vector3f(gameObjectPosNode["x"].asFloat(), gameObjectPosNode["y"].asFloat(), gameObjectPosNode["z"].asFloat());

        godd.color = Vector3f(gameObjectColorNode["r"].asFloat(), gameObjectColorNode["g"].asFloat(), gameObjectColorNode["b"].asFloat());

        godd.mass = gameObjectPhysNode["mass"].asFloat();
        godd.isDynamic = gameObjectPhysNode["isDynamic"].asBool();
        // optional physics properties with sensible defaults
        if (gameObjectPhysNode.isMember("friction"))
            godd.friction = gameObjectPhysNode["friction"].asFloat();
        else
            godd.friction = 0.1f;

        if (gameObjectPhysNode.isMember("restitution"))
            godd.restitution = gameObjectPhysNode["restitution"].asFloat();
        else
            godd.restitution = 0.0f;

        if (gameObjectPhysNode.isMember("linearDamping"))
            godd.linearDamping = gameObjectPhysNode["linearDamping"].asFloat();
        else
            godd.linearDamping = 0.05f;

        if (gameObjectPhysNode.isMember("angularDamping"))
            godd.angularDamping = gameObjectPhysNode["angularDamping"].asFloat();
        else
            godd.angularDamping = 0.1f;

        if (gameObjectPhysNode.isMember("rollingFriction"))
            godd.rollingFriction = gameObjectPhysNode["rollingFriction"].asFloat();
        else
            godd.rollingFriction = 0.0f;

        if (gameObjectPhysNode.isMember("spinningFriction"))
            godd.spinningFriction = gameObjectPhysNode["spinningFriction"].asFloat();
        else
            godd.spinningFriction = 0.0f;
        godd.name = gameObjectNode["name"].asString();

        debugSceneData.gameObjectDebugData.push_back(godd);
    }

    fileStream.close();

    return debugSceneData;
}