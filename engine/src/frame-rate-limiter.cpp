#include "frame-rate-limiter.h"
#include "engine-api.h"
#include <thread>
#include "SDL2/SDL.h"
#include <iostream>

// the desired frame rate
#define FRAME_RATE_LIMIT 60

// keep this many frames worth of FPS measurements to compute a moving average for smoother FPS display
#define FRAME_HISTORY 10

using namespace std;

static FrameRateLimiter *s_instance = NULL;

static void frame_rate_limiter_init(void)
{
    FrameRateLimiter::Instance()->Init();
}

static FrameCallbackResult frame_rate_limiter_next_frame(void)
{
    FrameRateLimiter::Instance()->NextFrame();
    return CONTINUE;
}

FrameRateLimiter *FrameRateLimiter::Instance()
{
    if (s_instance == NULL)
    {
        s_instance = new FrameRateLimiter();
    }

    return s_instance;
}

FrameRateLimiter::FrameRateLimiter()
{
    engine_register_module_init_callback(frame_rate_limiter_init);
    engine_register_frame_callback(frame_rate_limiter_next_frame);
}

void FrameRateLimiter::Init()
{
    // nothing to initialize for now
}

void FrameRateLimiter::NextFrame()
{
    static uint64_t lastFrameTime = 0;

    if (m_measuredFps.size() <= FRAME_HISTORY)
    {
        // seed the FPS history with the target frame rate to avoid skewed averages at startup
        m_measuredFps.push_back(FRAME_RATE_LIMIT);
        SDL_Delay(1000 / FRAME_RATE_LIMIT);
    }
    else
    {
        // drop the oldest frame's FPS from the history
        m_measuredFps.erase(m_measuredFps.begin());

        // calculate the current frame's FPS and add it to the history
        uint64_t currentTime = SDL_GetTicks();
        float currentFps = 1000.0f / (currentTime - lastFrameTime);
        m_measuredFps.push_back(currentFps);

        // compute average FPS over the history for smoother display
        float avgFps = GetAverageFps();

        // determine how long to sleep to make the average frame time match the target frame rate
        float avgFrameTime = 1000.0f / avgFps;
        float targetFrameTime = 1000.0f / FRAME_RATE_LIMIT;
        if (avgFrameTime < targetFrameTime)
        {
            uint64_t sleepTime = (uint64_t)(targetFrameTime - avgFrameTime);
            SDL_Delay(sleepTime);
        }
    }

    lastFrameTime = SDL_GetTicks();
}

float FrameRateLimiter::GetAverageFps() const
{
    // compute average FPS over the history for smoother display
    float avgFps = 0.0f;
    for (float fps : m_measuredFps)
    {
        avgFps += fps;
    }
    avgFps /= m_measuredFps.size();
    return avgFps;
}