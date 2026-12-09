#ifndef MSWPR_GAME_TIMER_RENDERER_HPP
#define MSWPR_GAME_TIMER_RENDERER_HPP

#include "core/fwd.hpp"
#include "gui/fwd.hpp"

#include <cstddef>

namespace mswpr
{
  class game_timer_renderer
  {
  public:
    game_timer_renderer(mswpr::texture_manager& texture_manager, size_t window_width);
    void draw(const game_timer& timer);

  private:
    mswpr::texture_manager& d_texture_manager;
    size_t d_window_width;
  };
}  // namespace mswpr

#endif  // MSWPR_GAME_TIMER_RENDERER_HPP
