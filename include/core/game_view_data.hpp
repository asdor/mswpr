#ifndef MSWPR_GAME_VIEW_DATA_HPP
#define MSWPR_GAME_VIEW_DATA_HPP

namespace mswpr
{
  class game_view_data
  {
  public:
    game_view_data();

    void reset();

    void set_ending(bool is_ending);
    bool is_ending() const;

  private:
    bool d_is_ending;
  };
}  // namespace mswpr

#endif  // MSWPR_GAME_VIEW_DATA_HPP
