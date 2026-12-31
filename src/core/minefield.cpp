#include <queue>

#include "core/adjacent_cells_iterator.hpp"
#include "core/debug_utils.hpp"
#include "core/game_difficulty.hpp"
#include "core/minefield.hpp"
#include "core/types.hpp"

// namespace
// {
//   constexpr bool PRINT_FIELD = false;
// }  // namespace

namespace mswpr
{
  minefield::minefield(const mswpr::game_difficulty& difficulty) :
    d_width(difficulty.field_width),
    d_height(difficulty.field_height),
    d_bombs_cnt(difficulty.mines_count),
    d_unopened_cnt(d_width * d_height),
    d_grid(d_width, d_height)
  {
  }

  size_t minefield::get_width() const
  {
    return d_width;
  }

  size_t minefield::get_height() const
  {
    return d_height;
  }

  size_t minefield::get_bomb_cnt() const
  {
    return d_bombs_cnt;
  }

  const cell_grid& minefield::get_grid() const
  {
    return d_grid;
  }

  const cell& minefield::operator[](size_t i_x, size_t i_y) const
  {
    return d_grid[i_x, i_y];
  }

  void minefield::reset()
  {
    d_grid.reset();

    d_unopened_cnt = d_width * d_height;
  }

  cell_state minefield::get_cell_state(size_t x, size_t y) const
  {
    const auto cell = d_grid[x, y];
    return cell.get_state();
  }

  cell_value minefield::get_cell_value(size_t x, size_t y) const
  {
    const auto cell = d_grid[x, y];
    return cell.get_value();
  }

  bool minefield::is_deminied() const
  {
    return d_unopened_cnt == d_bombs_cnt;
  }

  int minefield::get_value(size_t x, size_t y) const
  {
    const auto cell = d_grid[x, y];
    return !cell.is_bomb() ? enum_to<int>(cell.get_value()) : -1;
  }

  open_cell_result minefield::open_cell(size_t i_x, size_t i_y)
  {
    auto& cell = d_grid[i_x, i_y];
    const auto result = cell.open();
    if (result == open_cell_result::OPENED)
      --d_unopened_cnt;

    return result;
  }

  void minefield::toggle_flag(size_t x, size_t y)
  {
    auto& cell = d_grid[x, y];
    cell.toggle_flag();
  }

  void minefield::detonate_bomb(size_t x, size_t y)
  {
    auto& cell = d_grid[x, y];
    if (!cell.is_bomb())
      return;

    cell.open();
  }

  open_cell_result minefield::reveal_closed(size_t base_x, size_t base_y)
  {
    if (const auto result = open_cell(base_x, base_y); result != open_cell_result::OPENED)
      return result;

    if (!d_grid[base_x, base_y].is_empty())
      return open_cell_result::OPENED;

    std::queue<cell_coord> cells;
    cells.emplace(base_x, base_y);

    while (!cells.empty())
    {
      const auto cell = cells.front();
      cells.pop();

      for (const auto [x, y] : fetch_adjacent_cells(cell, d_width, d_height))
      {
        const auto& elem = d_grid[x, y];
        if (open_cell(x, y) == open_cell_result::OPENED && elem.is_empty())
          cells.emplace(x, y);
      }
    }

    return open_cell_result::OPENED;
  }
}  // namespace mswpr
