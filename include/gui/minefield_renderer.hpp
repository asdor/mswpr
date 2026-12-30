#ifndef MSWPR_MINEFIELD_RENDERER_HPP
#define MSWPR_MINEFIELD_RENDERER_HPP

#include "core/cell.hpp"
#include "core/fwd.hpp"
#include "core/types.hpp"
#include "gui/fwd.hpp"

namespace mswpr
{
  class minefield_renderer
  {
  public:
    minefield_renderer(mswpr::texture_manager& texture_manager);
    void draw(const mswpr::game_view_data& view_data, const minefield& field);

    static mswpr::sprite_type get_sprite_for_bomb(mswpr::cell_state state, bool is_ending);
    static mswpr::sprite_type get_sprite_for_number(mswpr::cell_state state, mswpr::cell_value value, bool is_ending);

  private:
    mswpr::texture_manager& d_texture_manager;
  };
}  // namespace mswpr

#endif  // MSWPR_MINEFIELD_RENDERER_HPP
