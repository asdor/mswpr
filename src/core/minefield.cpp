#include "core/minefield.hpp"
#include "core/adjacent_cells_iterator.hpp"
#include "core/debug_utils.hpp"
#include "core/game_difficulty.hpp"
#include "core/types.hpp"

#include <mdspan>
#include <queue>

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

  void minefield::open_cell(size_t i_x, size_t i_y)
  {
    auto& cell = d_grid[i_x, i_y];
    cell.set_state(cell_state::OPENED);
    --d_unopened_cnt;
  }

  void minefield::toggle_flag(size_t x, size_t y)
  {
    auto& cell = d_grid[x, y];
    if (cell.is_flagged())
    {
      cell.set_state(cell_state::CLOSED);
    }
    else if (cell.is_closed())
    {
      cell.set_state(cell_state::FLAGGED);
    }
  }

  void minefield::detonate_bomb(size_t x, size_t y)
  {
    auto& cell = d_grid[x, y];
    if (!cell.is_bomb())
      return;

    // is_detonated?
    cell.set_state(cell_state::DETONATED);
  }

  open_cell_result minefield::reveal_closed(size_t base_x, size_t base_y)
  {
    auto& base_cell = d_grid[base_x, base_y];
    if (!base_cell.is_closed())
    {
      return open_cell_result::OPENED;
    }

    if (base_cell.is_bomb())
    {
      detonate_bomb(base_x, base_y);
      return open_cell_result::DETONATED;
    }

    if (!base_cell.is_bomb() && !base_cell.is_empty())
    {
      open_cell(base_x, base_y);
      return open_cell_result::OPENED;
    }

    std::queue<cell_coord> cells;
    cells.emplace(base_x, base_y);
    std::vector<int> visited(d_width * d_height, 0);
    std::mdspan<int, std::dextents<int, 2>, std::layout_left> vis(visited.data(), d_width, d_height);

    while (!cells.empty())
    {
      auto cell = cells.front();
      cells.pop();
      if (vis[cell.x, cell.y])
        continue;

      open_cell(cell.x, cell.y);
      vis[cell.x, cell.y] = 1;

      for (const auto [x, y] : fetch_adjacent_cells(cell, d_width, d_height))
      {
        auto& elem = d_grid[x, y];
        if (!vis[x, y] && elem.is_empty() && !elem.is_flagged())
        {
          cells.emplace(x, y);
        }
        else if (elem.is_closed() && !elem.is_flagged() && !elem.is_bomb())
        {
          open_cell(x, y);
          vis[x, y] = 1;
        }
      }
    }

    return open_cell_result::OPENED;
  }

  void minefield::flag_bombs()
  {
    for (size_t y = 0; y < d_height; ++y)
    {
      for (size_t x = 0; x < d_width; ++x)
      {
        auto& cell = d_grid[x, y];
        if (cell.is_bomb() && !cell.is_flagged())
        {
          toggle_flag(x, y);
        }
      }
    }
  }

  void minefield::reveal_bombs()
  {
    for (auto& cell : d_grid)
    {
      if (cell.is_bomb() && !cell.is_flagged() && !cell.is_detonated())
      {
        cell.set_state(cell_state::NOT_FLAGGED_BOMB);
      }
    }
  }

}  // namespace mswpr
