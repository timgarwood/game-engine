#ifndef _FRAME_RATE_LIMITER_H
#define _FRAME_RATE_LIMITER_H

#include "engine.h"
#include <vector>

class FrameRateLimiter
{
public:
    static FrameRateLimiter *Instance();
    void Init();
    void NextFrame();
    float GetAverageFps() const;

private:
    FrameRateLimiter();
    std::vector<float> m_measuredFps;
};

#endif