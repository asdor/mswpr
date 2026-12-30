#ifndef MSWPR_SPRITE_SELECTOR_HPP
#define MSWPR_SPRITE_SELECTOR_HPP

#include "core/cell.hpp"
#include "core/types.hpp"

namespace mswpr
{
  sprite_type get_sprite_for_bomb(cell_state state, bool is_ending);
  sprite_type get_sprite_for_number(cell_state state, cell_value value, bool is_ending);
}  // namespace mswpr

#endif  // MSWPR_SPRITE_SELECTOR_HPP
