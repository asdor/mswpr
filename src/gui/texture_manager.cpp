#include "gui/texture_manager.hpp"
#include "core/types.hpp"
#include "gui/logger.hpp"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>

#include <format>
#include <stdexcept>
#include <string>

namespace mswpr
{
  void texture_manager::init(mswpr::sdl_renderer_t renderer, const std::string& sprite_path)
  {
    d_renderer = renderer;
    d_sprite_texture = load_texture(d_renderer, sprite_path);

    constexpr int FACE_SIZE = 26;
    d_faces_config[enum_to<size_t>(face_type::SMILE_NOT_PRESSED)] = { .x = 0, .y = 55, .w = FACE_SIZE, .h = FACE_SIZE };
    d_faces_config[enum_to<size_t>(face_type::WAITING)] = { .x = 27, .y = 55, .w = FACE_SIZE, .h = FACE_SIZE };
    d_faces_config[enum_to<size_t>(face_type::DEAD)] = { .x = 2 * 27, .y = 55, .w = FACE_SIZE, .h = FACE_SIZE };
    d_faces_config[enum_to<size_t>(face_type::BOSS)] = { .x = 3 * 27, .y = 55, .w = FACE_SIZE, .h = FACE_SIZE };
    d_faces_config[enum_to<size_t>(face_type::SMILE_PRESSED)] = {
      .x = 4 * 27, .y = 55, .w = FACE_SIZE, .h = FACE_SIZE
    };

    constexpr int CELL_SIZE = 16;
    d_sprites_config[enum_to<size_t>(sprite_type::EMPTY_OPENED)] = { .x = 0, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::ONE)] = { .x = 16, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::TWO)] = { .x = 32, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::THREE)] = { .x = 48, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::FOUR)] = { .x = 64, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::FIVE)] = { .x = 80, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::SIX)] = { .x = 96, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::SEVEN)] = { .x = 112, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::EIGHT)] = { .x = 128, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE };

    d_sprites_config[enum_to<size_t>(sprite_type::EMPTY_CLOSED)] = { .x = 0, .y = 16, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::BOMB)] = { .x = 32, .y = 16, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::FLAG)] = { .x = 48, .y = 16, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::BOMB_FAILED)] = { .x = 64, .y = 16, .w = CELL_SIZE, .h = CELL_SIZE };
    d_sprites_config[enum_to<size_t>(sprite_type::BOMB_RED)] = { .x = 80, .y = 16, .w = CELL_SIZE, .h = CELL_SIZE };

    static constexpr int DIGIT_WIDTH = 11;
    static constexpr int DIGIT_HEIGHT = 21;
    d_display_digits_config[enum_to<size_t>(display_digits_type::EMPTY_DISPLAY)] = {
      .x = 28, .y = 82, .w = 41, .h = 25
    };

    for (auto i = enum_to<size_t>(display_digits_type::ZERO); i <= enum_to<size_t>(display_digits_type::MINUS); ++i)
    {
      const size_t rect_x = (DIGIT_WIDTH + 1) * (i - enum_to<size_t>(display_digits_type::ZERO));
      d_display_digits_config[i] = { .x = static_cast<int>(rect_x), .y = 33, .w = DIGIT_WIDTH, .h = DIGIT_HEIGHT };
    }

    static constexpr int BORDER_WIDTH = 12;
    static constexpr int BORDER_TOP_HEIGHT = 11;
    static constexpr int BORDER_BOTTOM_HEIGHT = 12;
    static constexpr int BORDER_STRIP_SIZE = 1;
    d_border_config[enum_to<size_t>(border_type::TOP_LEFT)] = {
      .x = 0, .y = 82, .w = BORDER_WIDTH, .h = BORDER_TOP_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::TOP_RIGHT)] = {
      .x = 15, .y = 82, .w = BORDER_WIDTH, .h = BORDER_TOP_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::HUD_TOP)] = {
      .x = 13, .y = 82, .w = BORDER_STRIP_SIZE, .h = BORDER_TOP_HEIGHT
    };

    d_border_config[enum_to<size_t>(border_type::HUD_LEFT)] = {
      .x = 0, .y = 94, .w = BORDER_WIDTH, .h = BORDER_STRIP_SIZE
    };
    d_border_config[enum_to<size_t>(border_type::HUD_RIGHT)] = {
      .x = 15, .y = 94, .w = BORDER_WIDTH, .h = BORDER_STRIP_SIZE
    };
    d_border_config[enum_to<size_t>(border_type::DIVIDER_LEFT)] = {
      .x = 0, .y = 96, .w = BORDER_WIDTH, .h = BORDER_TOP_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::DIVIDER_MIDDLE)] = {
      .x = 13, .y = 96, .w = BORDER_STRIP_SIZE, .h = BORDER_TOP_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::DIVIDER_RIGHT)] = {
      .x = 15, .y = 96, .w = BORDER_WIDTH, .h = BORDER_TOP_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::FIELD_LEFT)] = {
      .x = 0, .y = 108, .w = BORDER_WIDTH, .h = BORDER_STRIP_SIZE
    };
    d_border_config[enum_to<size_t>(border_type::FIELD_RIGHT)] = {
      .x = 15, .y = 108, .w = BORDER_WIDTH, .h = BORDER_STRIP_SIZE
    };
    d_border_config[enum_to<size_t>(border_type::BOTTOM_LEFT)] = {
      .x = 0, .y = 110, .w = BORDER_WIDTH, .h = BORDER_BOTTOM_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::BOTTOM_RIGHT)] = {
      .x = 15, .y = 110, .w = BORDER_WIDTH, .h = BORDER_BOTTOM_HEIGHT
    };
    d_border_config[enum_to<size_t>(border_type::FIELD_BOTTOM)] = {
      .x = 13, .y = 110, .w = BORDER_STRIP_SIZE, .h = BORDER_BOTTOM_HEIGHT
    };
  }

  void texture_manager::draw(face_type i_face, SDL_Rect i_dst)
  {
    render_sprite(i_face, i_dst, d_faces_config);
  }

  void texture_manager::draw(sprite_type i_sprite, SDL_Rect i_dst)
  {
    render_sprite(i_sprite, i_dst, d_sprites_config);
  }

  void texture_manager::draw(mswpr::display_digits_type i_digits, SDL_Rect i_dst)
  {
    render_sprite(i_digits, i_dst, d_display_digits_config);
  }

  void texture_manager::draw(mswpr::border_type i_border, SDL_Rect i_dst)
  {
    render_sprite(i_border, i_dst, d_border_config);
  }

  mswpr::sdl_texture_t texture_manager::load_texture(mswpr::sdl_renderer_t renderer, const std::string& path)
  {
    spdlog::get("engine")->debug("Loading texture from path: {}.", path);
    mswpr::sdl_texture_t texture(IMG_LoadTexture(renderer.get(), path.c_str()), mswpr::sdl_deleter{});
    if (!texture)
    {
      const auto err_msg = std::format("Failed to open {}, error: {}.", path, SDL_GetError());
      spdlog::get("engine")->error(err_msg);
      throw std::runtime_error(err_msg);
    }

    // Issue with subpixel rendering: https://github.com/libsdl-org/SDL/issues/13329
    SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_NEAREST);

    return texture;
  }

}  // namespace mswpr
