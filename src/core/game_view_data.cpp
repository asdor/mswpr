#include "core/game_view_data.hpp"

mswpr::game_view_data::game_view_data() : d_cells_view_mode(mswpr::cells_view_mode::AS_PLAYING)
{
}

void mswpr::game_view_data::reset()
{
  d_cells_view_mode = mswpr::cells_view_mode::AS_PLAYING;
}

void mswpr::game_view_data::set_cells_view_mode(cells_view_mode cells_view_mode)
{
  d_cells_view_mode = cells_view_mode;
}

mswpr::cells_view_mode mswpr::game_view_data::get_cells_view_mode() const
{
  return d_cells_view_mode;
}
