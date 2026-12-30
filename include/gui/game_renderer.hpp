#ifndef MSWPR_GAME_RENDERER_HPP
#define MSWPR_GAME_RENDERER_HPP

#include "core/fwd.hpp"
#include "core/mines_counter.hpp"
#include "gui/menu_bar_renderer.hpp"
#include "gui/sdl_helper.hpp"
#include "gui/texture_manager.hpp"

#include <string>

namespace mswpr
{
  class game_renderer
  {
  public:
    game_renderer(const std::string& title, size_t field_width, size_t field_height, size_t xpos, size_t ypos);

    void resize_window(size_t field_width, size_t field_height);

    void render(const mswpr::game_view_data& view_data,
                const mswpr::minefield& field,
                mswpr::face_type face,
                const mswpr::mines_counter& counter,
                const mswpr::game_timer& timer);

    bool is_inside_face(int mouse_x, int mouse_y);
    bool is_inside_field(int mouse_x, int mouse_y);

    void show_modal_window(const std::string& title, const std::string& text);

    mswpr::menu_clicked_item get_menu_clicked_item() const;

  private:
    mswpr::sdl_init_t d_sdl_init;
    mswpr::sdl_window_t d_window;
    mswpr::sdl_renderer_t d_renderer;
    mswpr::imgui_context_t d_imgui_context_t;

    mswpr::texture_manager d_texture_manager;

    SDL_Rect d_face_rect;
    SDL_Rect d_field_rect;
    size_t d_window_width;
    size_t d_window_height;

    mswpr::menu_bar_renderer d_menu_bar;
  };
}  // namespace mswpr

#endif  // MSWPR_GAME_RENDERER_HPP
