#include "core/cell.hpp"

#include <variant>

namespace
{
  mswpr::cell_state toggle_flag(mswpr::cell_state current_state)
  {
    switch (current_state)
    {
    case mswpr::cell_state::CLOSED:
      return mswpr::cell_state::FLAGGED;
    case mswpr::cell_state::FLAGGED:
      return mswpr::cell_state::CLOSED;
    default:
      return current_state;
    }
  }
}

namespace mswpr
{
  open_cell_result number::open()
  {
    switch (d_state)
    {
    case cell_state::OPENED:
    case cell_state::FLAGGED:
      return open_cell_result::IGNORED;
    case cell_state::CLOSED:
      d_state = cell_state::OPENED;
      return open_cell_result::OPENED;
    default:
      std::unreachable();
    }
  }

  void number::toggle_flag()
  {
    d_state = ::toggle_flag(d_state);
  }

  cell_value number::get_value() const
  {
    return d_value;
  }

  cell_state number::get_state() const
  {
    return d_state;
  }

  void number::set_state(cell_state new_state)
  {
    d_state = new_state;
  }

  open_cell_result bomb::open()
  {
    switch (d_state)
    {
    case cell_state::FLAGGED:
      return open_cell_result::IGNORED;
    case cell_state::OPENED:
    case cell_state::CLOSED:
      d_state = cell_state::OPENED;
      return open_cell_result::DETONATED;
    default:
      std::unreachable();
    }
  }

  void bomb::toggle_flag()
  {
    d_state = ::toggle_flag(d_state);
  }

  cell_value bomb::get_value() const
  {
    return cell_value::BOMB;
  }

  cell_state bomb::get_state() const
  {
    return d_state;
  }

  void bomb::set_state(cell_state new_state)
  {
    d_state = new_state;
  }

  open_cell_result cell::open()
  {
    return std::visit([](auto& x) { return x.open(); }, d_cell);
  }

  void cell::toggle_flag()
  {
    return std::visit([](auto& x) { x.toggle_flag(); }, d_cell);
  }

  cell_value cell::get_value() const
  {
    return std::visit([](const auto& x) { return x.get_value(); }, d_cell);
  }

  cell_state cell::get_state() const
  {
    return std::visit([](const auto& x) { return x.get_state(); }, d_cell);
  }

  void cell::set_state(cell_state new_state)
  {
    return std::visit([new_state](auto& x) { x.set_state(new_state); }, d_cell);
  }

  bool cell::is_empty() const
  {
    return get_value() == cell_value::EMPTY;
  }

  bool cell::is_bomb() const
  {
    return get_value() == cell_value::BOMB;
  }

  bool cell::is_closed() const
  {
    return get_state() == cell_state::CLOSED;
  }

  bool cell::is_opened() const
  {
    return get_state() == cell_state::OPENED;
  }

  bool cell::is_flagged() const
  {
    return get_state() == cell_state::FLAGGED;
  }

  bool cell::is_detonated() const
  {
    return is_bomb() && is_opened();
  }

  bool cell::is_not_flagged_bomb() const
  {
    return get_state() == cell_state::NOT_FLAGGED_BOMB;
  }
}  // namespace mswpr
