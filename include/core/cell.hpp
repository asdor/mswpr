#ifndef MSWPR_CELL_HPP
#define MSWPR_CELL_HPP

#include <compare>
#include <cstddef>
#include <type_traits>
#include <variant>

namespace mswpr
{
  enum class cell_value : std::size_t
  {
    EMPTY = 0,
    ONE,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    BOMB
  };

  enum class cell_state
  {
    CLOSED,
    OPENED,
    FLAGGED,
    DETONATED,
    NOT_FLAGGED_BOMB
  };

  enum class open_cell_result
  {
    IGNORED,
    OPENED,
    DETONATED
  };

  class number
  {
  public:
    constexpr number(cell_value value) : d_value(value), d_state(cell_state::CLOSED)
    {
    }

    open_cell_result open();
    void toggle_flag();

    cell_value get_value() const;
    cell_state get_state() const;

  private:
    cell_value d_value;
    cell_state d_state;
  };

  class bomb
  {
  public:
    constexpr bomb() : d_state(cell_state::CLOSED)
    {
    }

    open_cell_result open();
    void toggle_flag();

    cell_value get_value() const;
    cell_state get_state() const;

    // This temporary method should gone once flagging bombs at the end of ther game will be moved to renderer
    void tmp_set_not_flagged_bomb();

  private:
    cell_state d_state;
  };

  class cell
  {
  public:
    constexpr cell() : d_cell(std::in_place_type<bomb>)
    {
    }

    constexpr cell(cell_value value) : d_cell(std::in_place_type<number>, value)
    {
    }

    open_cell_result open();
    void toggle_flag();

    cell_value get_value() const;
    cell_state get_state() const;
    void tmp_set_not_flagged_bomb();

    bool is_empty() const;
    bool is_bomb() const;

    bool is_closed() const;
    bool is_opened() const;
    bool is_flagged() const;
    bool is_detonated() const;
    bool is_not_flagged_bomb() const;

  private:
    std::variant<number, bomb> d_cell;
  };
  static_assert(std::is_trivially_copyable_v<cell>);
  static_assert(std::is_trivially_move_constructible_v<cell>);

  struct cell_coord
  {
    size_t x;
    size_t y;

    auto operator<=>(const cell_coord&) const = default;
  };

}  // namespace mswpr

#endif  // MSWPR_CELL_HPP
