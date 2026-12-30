#include "core/game_view_data.hpp"

mswpr::game_view_data::game_view_data() : d_is_ending(false)
{
}

void mswpr::game_view_data::reset()
{
  d_is_ending = false;
}

void mswpr::game_view_data::set_ending(bool is_ending)
{
  d_is_ending = is_ending;
}

bool mswpr::game_view_data::is_ending() const
{
  return d_is_ending;
}
