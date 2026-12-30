#include "gui/minefield_renderer.hpp"
#include "core/game_config.hpp"
#include "core/game_view_data.hpp"
#include "core/minefield.hpp"
#include "core/types.hpp"
#include "gui/texture_manager.hpp"

#include <SDL3/SDL_rect.h>

mswpr::minefield_renderer::minefield_renderer(mswpr::texture_manager& texture_manager) :
  d_texture_manager(texture_manager)
{
}

mswpr::sprite_type mswpr::minefield_renderer::get_sprite_for_bomb(mswpr::cell_state state, bool is_ending)
{
  switch (state)
  {
  case mswpr::cell_state::CLOSED:
    return is_ending ? mswpr::sprite_type::BOMB_FAILED : mswpr::sprite_type::EMPTY_CLOSED;
  case mswpr::cell_state::FLAGGED:
    return mswpr::sprite_type::FLAG;
  case mswpr::cell_state::OPENED:
    return mswpr::sprite_type::BOMB_RED;
  default:
    return mswpr::sprite_type::EMPTY_CLOSED;
  }
}

mswpr::sprite_type mswpr::minefield_renderer::get_sprite_for_number(mswpr::cell_state state,
                                                                    mswpr::cell_value value,
                                                                    bool /*is_ending*/)
{
  switch (state)
  {
  case mswpr::cell_state::CLOSED:
    return mswpr::sprite_type::EMPTY_CLOSED;
  case mswpr::cell_state::FLAGGED:
    return mswpr::sprite_type::FLAG;
  case mswpr::cell_state::OPENED:
    return mswpr::to_sprite<mswpr::sprite_type, mswpr::sprite_type::EMPTY_OPENED>(value);
  default:
    return mswpr::sprite_type::EMPTY_CLOSED;
  }
}

void mswpr::minefield_renderer::draw(const mswpr::game_view_data& view_data, const minefield& field)
{
  for (size_t y = 0; y < field.get_height(); ++y)
  {
    for (size_t x = 0; x < field.get_width(); ++x)
    {
      const auto cell_x = static_cast<int>(x * mswpr::layout::CELL_WIDTH) + mswpr::layout::BORDER_WIDTH;
      const auto cell_y = static_cast<int>(y * mswpr::layout::CELL_HEIGHT) + mswpr::layout::BOARD_OFFSET_Y;
      const SDL_Rect dst_rect = {
        .x = cell_x,
        .y = cell_y,
        .w = mswpr::layout::CELL_WIDTH,
        .h = mswpr::layout::CELL_HEIGHT,
      };

      const auto state = field.get_cell_state(x, y);
      const auto is_ending = view_data.is_ending();
      const auto sprite = (field.get_cell_value(x, y) == cell_value::BOMB)
                            ? get_sprite_for_bomb(state, is_ending)
                            : get_sprite_for_number(state, field.get_cell_value(x, y), is_ending);

      d_texture_manager.draw(sprite, dst_rect);
    }
  }
}
