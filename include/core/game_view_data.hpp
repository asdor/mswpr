#ifndef MSWPR_GAME_VIEW_DATA_HPP
#define MSWPR_GAME_VIEW_DATA_HPP

namespace mswpr
{
  enum class cells_view_mode
  {
    AS_PLAYING,
    AS_DEFEAT,
    AS_VICTORY
  };

  class game_view_data
  {
  public:
    game_view_data();

    void reset();

    void set_cells_view_mode(cells_view_mode cells_view_mode);
    cells_view_mode get_cells_view_mode() const;

  private:
    cells_view_mode d_cells_view_mode;
  };
}  // namespace mswpr

#endif  // MSWPR_GAME_VIEW_DATA_HPP
