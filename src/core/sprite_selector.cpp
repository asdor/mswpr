#include "core/sprite_selector.hpp"
#include "core/game_view_data.hpp"

mswpr::sprite_type mswpr::get_sprite_for_bomb(mswpr::cell_state state, mswpr::cells_view_mode cells_view_mode)
{
  switch (state)
  {
  case mswpr::cell_state::CLOSED:
  {
    if (cells_view_mode == cells_view_mode::AS_DEFEAT)
      return mswpr::sprite_type::BOMB;
    else if (cells_view_mode == cells_view_mode::AS_PLAYING)
      return mswpr::sprite_type::EMPTY_CLOSED;
    else if (cells_view_mode == cells_view_mode::AS_VICTORY)
      return mswpr::sprite_type::FLAG;
  }
  case mswpr::cell_state::FLAGGED:
    return mswpr::sprite_type::FLAG;
  case mswpr::cell_state::OPENED:
    return mswpr::sprite_type::BOMB_RED;
  default:
    return mswpr::sprite_type::EMPTY_CLOSED;
  }
}

mswpr::sprite_type mswpr::get_sprite_for_number(mswpr::cell_state state,
                                                mswpr::cell_value value,
                                                mswpr::cells_view_mode cells_view_mode)
{
  switch (state)
  {
  case mswpr::cell_state::CLOSED:
    return mswpr::sprite_type::EMPTY_CLOSED;
  case mswpr::cell_state::FLAGGED:
    return cells_view_mode == mswpr::cells_view_mode::AS_PLAYING ? mswpr::sprite_type::FLAG
                                                                 : mswpr::sprite_type::BOMB_FAILED;
  case mswpr::cell_state::OPENED:
    return mswpr::to_sprite<mswpr::sprite_type, mswpr::sprite_type::EMPTY_OPENED>(value);
  default:
    return mswpr::sprite_type::EMPTY_CLOSED;
  }
}
