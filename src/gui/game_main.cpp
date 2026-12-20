#include "gui/game_engine.hpp"

#ifdef __EMSCRIPTEN__
#  include <emscripten.h>
#  include <emscripten/html5.h>
#endif

#include <iostream>

#ifdef __EMSCRIPTEN__
namespace
{
  void mswpr_emscripten_iter(void* user_data)
  {
    auto* engine_ptr = static_cast<mswpr::game_engine*>(user_data);
    if (!engine_ptr)
    {
      std::cerr << "Exiting by condition !engine_ptr" << '\n';
      return;
    }

    try
    {
      mswpr::game_engine& engine = *engine_ptr;
      if (!engine.running())
      {
        delete engine_ptr;
        return;
      }

      engine.handle_input();
      engine.update();
      engine.render();

      return;
    }
    catch (std::exception& e)
    {
      std::cerr << "The game was terminated with exception: " << e.what() << '\n';
      delete engine_ptr;
      return;
    }
  }
}
#endif

int main()
{
#ifdef __EMSCRIPTEN__
  auto* engine = new mswpr::game_engine("mswpr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
  emscripten_set_main_loop_arg(mswpr_emscripten_iter, engine, 0, false);
#else
  try
  {
    mswpr::game_engine engine("mswpr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

    while (engine.running())
    {
      engine.handle_input();
      engine.update();
      engine.render();

      engine.limit_fps();
    }
  }
  catch (std::exception& e)
  {
    std::cerr << "The game was terminated with exception: " << e.what() << '\n';
    return -1;
  }
#endif

  return 0;
}
