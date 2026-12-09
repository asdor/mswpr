#ifndef MSWPR_GAME_DIFFICULTY_HPP
#define MSWPR_GAME_DIFFICULTY_HPP

#include <cstddef>

namespace mswpr
{
  struct game_difficulty
  {
    size_t field_width;
    size_t field_height;
    size_t mines_count;
  };
}

#endif  // MSWPR_GAME_DIFFICULTY_HPP
