#include "core/debug_utils.hpp"
#include "core/cell_grid.hpp"
#include "core/types.hpp"

void mswpr::debug::display_grid_to_stream(std::ostream& io_os,
                                          const mswpr::cell_grid& i_grid,
                                          std::size_t i_width,
                                          std::size_t i_height)
{
  for (size_t y = 0; y < i_height; ++y)
  {
    for (size_t x = 0; x < i_width; ++x)
    {
      char cell_char = ' ';
      const auto& cell = i_grid[x, y];
      if (cell.is_bomb())
      {
        cell_char = '*';
      }
      else
      {
        const auto cell_value = cell.get_value();
        cell_char =
          cell_value == mswpr::cell_value::EMPTY ? ' ' : static_cast<char>('0' + (enum_to<std::size_t>(cell_value)));
      }

      io_os << cell_char;
    }
    io_os << '\n';
  }
}
