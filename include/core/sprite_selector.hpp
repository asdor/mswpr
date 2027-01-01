#ifndef MSWPR_SPRITE_SELECTOR_HPP
#define MSWPR_SPRITE_SELECTOR_HPP

#include "core/cell.hpp"
#include "core/game_view_data.hpp"
#include "core/types.hpp"

#include <cstddef>

namespace mswpr
{
  sprite_type get_sprite_for_bomb(cell_state state, mswpr::cells_view_mode cells_view_mode);
  sprite_type get_sprite_for_number(cell_state state, std::size_t value, mswpr::cells_view_mode cells_view_mode);
}  // namespace mswpr

#endif  // MSWPR_SPRITE_SELECTOR_HPP
