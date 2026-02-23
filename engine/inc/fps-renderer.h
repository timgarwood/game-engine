#ifndef _FPS_RENDERER_H
#define _FPS_RENDERER_H

#include "engine.h"

class FpsRenderer
{
public:
    static FpsRenderer *Instance();
    void Init();
    void Render();
    void TearDown();

private:
    FpsRenderer();
    static FpsRenderer *instance;

    // OpenGL font display list
    unsigned int m_fontListBase;
    bool m_initialized;

    void DrawCharacter(char c, float x, float y);
};

#endif
