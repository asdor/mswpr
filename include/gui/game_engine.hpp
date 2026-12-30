#ifndef MSWPR_GAME_ENGINE_HPP
#define MSWPR_GAME_ENGINE_HPP

#define SDL_MAIN_HANDLED

#include "core/game_timer.hpp"
#include "core/game_view_data.hpp"
#include "core/minefield.hpp"
#include "core/mines_counter.hpp"
#include "core/states/ending_state.hpp"
#include "core/states/generating_state.hpp"
#include "core/states/playing_state.hpp"
#include "core/states/state_machine.hpp"
#include "gui/game_renderer.hpp"
#include "gui/logger.hpp"

#include <exception>
#include <string>

namespace mswpr
{
  class game_engine
  {
  public:
    game_engine(const std::string& title);

    bool running() const;
    void handle_input();
    void update();
    void render();
    void limit_fps() const;

    void run_game();

    static void report_error(const std::exception& exception_instance);

  private:
    void make_tick();

    void process_click(bool is_released, int key);
    void change_difficulty(mswpr::menu_clicked_item menu_clicked_item);

    mswpr::logging_system d_loggers;
    mswpr::game_renderer d_renderer;

    mswpr::minefield d_minefield;
    mswpr::face_type d_face_type;
    mswpr::mines_counter d_counter;
    mswpr::game_timer d_timer;
    mswpr::game_view_data d_view_data;

    mswpr::state_machine d_state;

    Uint64 d_frame_start_ticks;

    bool d_is_running;
  };

}  // namespace mswpr

#endif  // MSWPR_GAME_ENGINE_HPP
