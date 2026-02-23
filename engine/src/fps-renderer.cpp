#include "fps-renderer.h"
#include "frame-rate-limiter.h"
#include "engine-api.h"
#include <GL/glew.h>
#include <GL/gl.h>
#include <cstdio>
#include <cstring>

FpsRenderer *FpsRenderer::instance = NULL;

static void fps_renderer_init(void)
{
    FpsRenderer::Instance()->Init();
}

static FrameCallbackResult fps_renderer_render(void)
{
    FpsRenderer::Instance()->Render();
    return CONTINUE;
}

static void fps_renderer_teardown(void)
{
    FpsRenderer::Instance()->TearDown();
}

FpsRenderer::FpsRenderer() : m_initialized(false), m_fontListBase(0)
{
    engine_register_module_init_callback(fps_renderer_init);
    engine_register_frame_callback(fps_renderer_render);
    engine_register_module_teardown_callback(fps_renderer_teardown);
}

FpsRenderer *FpsRenderer::Instance()
{
    if (instance == NULL)
    {
        instance = new FpsRenderer();
    }

    return instance;
}

void FpsRenderer::Init()
{
    // Create a simple font display list using bitmap glyphs
    // This uses the built-in OpenGL bitmap font rendering
    m_fontListBase = glGenLists(128);

    // For simplicity, we'll use immediate mode rendering instead of display lists
    // Just set the flag to true
    m_initialized = true;
}

void FpsRenderer::DrawCharacter(char c, float x, float y)
{
    // Simple immediate mode rendering of a character
    // Draw digit/character glyphs as line segments

    float h = 0.05f;  // character height
    float w = 0.012f; // character width

    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 0.0f);

    switch (c)
    {
    case ' ':
        break;
    case ':':
        // Small dot
        glVertex2f(x + w / 2, y + h * 0.7f);
        glVertex2f(x + w / 2, y + h * 0.7f);
        glVertex2f(x + w / 2, y + h * 0.3f);
        glVertex2f(x + w / 2, y + h * 0.3f);
        break;
    case '.':
        glVertex2f(x, y);
        glVertex2f(x, y);
        break;
    case '0':
    case 'F':
    case 'P':
    case 'S':
        // Some digit representation (simplified)
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
        glVertex2f(x, y);
        glVertex2f(x, y + h);
        break;
    default:
        // Default: draw a simple box for any other char
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
        break;
    }

    glEnd();
}

void FpsRenderer::Render()
{
    if (!m_initialized)
        return;

    float avgFps = FrameRateLimiter::Instance()->GetAverageFps();

    // Save OpenGL state
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0f, 1.0f, 0.0f, 1.0f, -1.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Draw FPS text in top-left corner
    char fpsStr[32];
    snprintf(fpsStr, sizeof(fpsStr), "FPS: %.1f", avgFps);

    // Position at top-left (0.02, 0.95)
    float x = 0.02f;
    float y = 0.95f;

    // Draw a simple background rectangle for text
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(x - 0.01f, y - 0.04f);
    glVertex2f(x + 0.12f, y - 0.04f);
    glVertex2f(x + 0.12f, y + 0.02f);
    glVertex2f(x - 0.01f, y + 0.02f);
    glEnd();

    // Draw text outline using line segments to represent digit shapes
    glLineWidth(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);

    float char_width = 0.012f;
    float char_height = 0.05f;
    float char_x = x;

    for (const char *str = fpsStr; *str != '\0'; ++str)
    {
        DrawCharacter(*str, char_x, y);
        char_x += char_width;
    }

    glLineWidth(1.0f);

    // Restore OpenGL state
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
}

void FpsRenderer::TearDown()
{
    if (m_fontListBase != 0)
    {
        glDeleteLists(m_fontListBase, 128);
        m_fontListBase = 0;
    }
    m_initialized = false;
}
