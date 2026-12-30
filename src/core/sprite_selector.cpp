#include "core/sprite_selector.hpp"

mswpr::sprite_type mswpr::get_sprite_for_bomb(mswpr::cell_state state, bool is_ending)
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

mswpr::sprite_type mswpr::get_sprite_for_number(mswpr::cell_state state,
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
