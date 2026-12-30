#include "gui/game_renderer.hpp"
#include "core/game_config.hpp"
#include "core/game_view_data.hpp"
#include "core/minefield.hpp"
#include "gui/border_renderer.hpp"
#include "gui/game_timer_renderer.hpp"
#include "gui/game_version.hpp"
#include "gui/logger.hpp"
#include "gui/menu_bar_renderer.hpp"
#include "gui/minefield_renderer.hpp"
#include "gui/mines_counter_renderer.hpp"
#include "gui/sdl_helper.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_pixels.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <spdlog/spdlog.h>

#include <filesystem>

namespace
{
  bool is_inside(const SDL_Rect& rect, int x, int y)
  {
    return x >= rect.x && x < rect.x + rect.w && y >= rect.y && y < rect.y + rect.h;
  }

  mswpr::sdl_window_t init_window(const std::string& title,
                                  size_t window_width,
                                  size_t window_height,
                                  size_t xpos,
                                  size_t ypos)
  {
    spdlog::get("engine")->debug("Window size: {} x {}.", window_width, window_height);

    const SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title.c_str());
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, static_cast<int64_t>(xpos));
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, static_cast<int64_t>(ypos));
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, static_cast<int64_t>(window_width));
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, static_cast<int64_t>(window_height));
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, true);

    auto* window = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);

    return mswpr::sdl_window_t(window, mswpr::sdl_deleter{});
  }
}  // namespace

mswpr::game_renderer::game_renderer(const std::string& title,
                                    size_t field_width,
                                    size_t field_height,
                                    size_t xpos,
                                    size_t ypos) :
  d_face_rect(),
  d_field_rect(),
  d_window_width(static_cast<size_t>(2) * mswpr::layout::BORDER_WIDTH + mswpr::layout::CELL_WIDTH * field_width),
  d_window_height(mswpr::layout::BOARD_OFFSET_Y + mswpr::layout::BORDER_WIDTH +
                  mswpr::layout::CELL_HEIGHT * field_height + mswpr::layout::MENU_BAR_HEIGHT)
{
  spdlog::get("engine")->info("mswpr version: {}.", mswpr::get_game_version());

  d_window = init_window(title, d_window_width, d_window_height, xpos, ypos);
  if (!d_window)
  {
    spdlog::get("engine")->error("Unable to create SDL_window: {}.", SDL_GetError());
    return;
  }

  spdlog::get("engine")->info("Window created.");

  d_renderer.reset(SDL_CreateRenderer(d_window.get(), nullptr), mswpr::sdl_deleter{});
  if (!d_renderer)
  {
    spdlog::get("engine")->error("Unable to create SDL_Renderer: {}.", SDL_GetError());
    return;
  }

  SDL_SetRenderDrawColor(d_renderer.get(), 190, 190, 190, SDL_ALPHA_OPAQUE);
  spdlog::get("engine")->info("Renderer created.");

  d_imgui_context_t = std::make_unique<mswpr::imgui_context_raii>(d_window, d_renderer);
  spdlog::get("engine")->info("ImGui context created.");
  mswpr::menu_bar_renderer::set_menu_bar_style();

  const std::filesystem::path path_to_binary = SDL_GetBasePath();
  const std::filesystem::path path_to_skin = path_to_binary / "assets/winxpskin.bmp";
  d_texture_manager.init(d_renderer, path_to_skin.string());

  const int face_x = static_cast<int>(field_width * mswpr::layout::CELL_WIDTH / 2 - mswpr::layout::FACE_WIDTH / 2) +
                     mswpr::layout::BORDER_WIDTH;
  d_face_rect = {
    .x = face_x, .y = mswpr::layout::HUD_OFFSET_Y, .w = mswpr::layout::FACE_WIDTH, .h = mswpr::layout::FACE_HEIGHT
  };

  d_field_rect = { .x = mswpr::layout::BORDER_WIDTH,
                   .y = mswpr::layout::BOARD_OFFSET_Y,
                   .w = static_cast<int>(mswpr::layout::CELL_WIDTH * field_width),
                   .h = static_cast<int>(mswpr::layout::CELL_HEIGHT * field_height) };

  if (!SDL_ShowWindow(d_window.get()))
  {
    spdlog::get("engine")->error("Unable to show SDL_Window: {}.", SDL_GetError());
    return;
  }
}

void mswpr::game_renderer::resize_window(size_t field_width, size_t field_height)
{
  d_window_width = static_cast<size_t>(2) * mswpr::layout::BORDER_WIDTH + mswpr::layout::CELL_WIDTH * field_width;
  d_window_height = mswpr::layout::BOARD_OFFSET_Y + mswpr::layout::BORDER_WIDTH +
                    mswpr::layout::CELL_HEIGHT * field_height + mswpr::layout::MENU_BAR_HEIGHT;
  SDL_SetWindowSize(d_window.get(), static_cast<int>(d_window_width), static_cast<int>(d_window_height));

  const int face_x = static_cast<int>(field_width * mswpr::layout::CELL_WIDTH / 2 - mswpr::layout::FACE_WIDTH / 2) +
                     mswpr::layout::BORDER_WIDTH;
  d_face_rect = {
    .x = face_x, .y = mswpr::layout::HUD_OFFSET_Y, .w = mswpr::layout::FACE_WIDTH, .h = mswpr::layout::FACE_HEIGHT
  };
  d_field_rect = { .x = mswpr::layout::BORDER_WIDTH,
                   .y = mswpr::layout::BOARD_OFFSET_Y,
                   .w = static_cast<int>(mswpr::layout::CELL_WIDTH * field_width),
                   .h = static_cast<int>(mswpr::layout::CELL_HEIGHT * field_height) };
}

bool mswpr::game_renderer::is_inside_face(int mouse_x, int mouse_y)
{
  return is_inside(d_face_rect, mouse_x, mouse_y);
}

bool mswpr::game_renderer::is_inside_field(int mouse_x, int mouse_y)
{
  return is_inside(d_field_rect, mouse_x, mouse_y);
}

mswpr::menu_clicked_item mswpr::game_renderer::get_menu_clicked_item() const
{
  return d_menu_bar.get_clicked_item();
}

void mswpr::game_renderer::render(const mswpr::game_view_data& view_data,
                                  const mswpr::minefield& field,
                                  mswpr::face_type face,
                                  const mswpr::mines_counter& counter,
                                  const mswpr::game_timer& timer)
{
  SDL_RenderClear(d_renderer.get());

  mswpr::mines_counter_renderer counter_renderer(d_texture_manager);
  counter_renderer.draw(counter);

  mswpr::game_timer_renderer timer_renderer(d_texture_manager, d_window_width);
  timer_renderer.draw(timer);

  d_texture_manager.draw(face, d_face_rect);

  mswpr::minefield_renderer field_renderer(d_texture_manager);
  field_renderer.draw(view_data, field);

  mswpr::border_renderer border(d_texture_manager, field.get_width(), field.get_height());
  border.draw();

  d_menu_bar.draw(d_renderer);

  SDL_RenderPresent(d_renderer.get());
}

void mswpr::game_renderer::show_modal_window(const std::string& title, const std::string& text)
{
  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), d_window.get());
}
