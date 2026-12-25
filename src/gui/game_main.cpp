#include "gui/game_engine.hpp"

int main()
{
  try
  {
    mswpr::game_engine engine("mswpr");
    engine.run_game();
  }
  catch (std::exception& e)
  {
    mswpr::game_engine::report_error(e);
    return -1;
  }

  return 0;
}
