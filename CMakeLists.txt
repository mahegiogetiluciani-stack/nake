#pragma once
// ============================================================
//  NakeEngine — Renderer.h  (OpenGL / SDL2)
// ============================================================
#include <string>

namespace Nake {

struct Color { float r, g, b, a; };
struct Rect  { float x, y, w, h; };
struct Vec2  { float x, y; };

class Renderer {
public:
    static Renderer& get();

    bool init(int w, int h, const std::string& title, bool fullscreen);
    void shutdown();

    void begin_frame();
    void end_frame();

    // Primitives de dessin (appelées depuis C++ ou Python)
    void clear(Color c = {0.1f, 0.1f, 0.15f, 1.0f});
    void draw_rect(Rect r, Color c, bool filled = true);
    void draw_circle(Vec2 center, float radius, Color c, bool filled = true);
    void draw_line(Vec2 a, Vec2 b, Color c, float thickness = 1.0f);
    void draw_texture(int tex_id, Rect dest, float rotation = 0.0f);
    void draw_text(const std::string& text, Vec2 pos, Color c, float size = 16.0f);

    // Gestion textures
    int  load_texture(const std::string& path);
    void unload_texture(int tex_id);

    // Caméra
    void set_camera(Vec2 position, float zoom = 1.0f);

    int width()  const { return m_w; }
    int height() const { return m_h; }

private:
    Renderer() = default;
    int   m_w = 0, m_h = 0;
    void* m_window  = nullptr;
    void* m_context = nullptr;
};

} // namespace Nake
