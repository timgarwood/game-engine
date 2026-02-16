#include "debug-scene-data.h"
#include <cstring>

DebugSceneData::DebugSceneData()
{
    memset(&cameraPosition, 0, sizeof(Vector3f));
    memset(&cameraForward, 0, sizeof(Vector3f));
    memset(&cameraUp, 0, sizeof(Vector3f));
}