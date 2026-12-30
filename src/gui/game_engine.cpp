#include "gui/game_engine.hpp"
#include "core/game_config.hpp"
#include "core/game_difficulty.hpp"
#include "core/game_view_data.hpp"
#include "core/states/state_machine.hpp"
#include "gui/game_version.hpp"

#ifdef __EMSCRIPTEN__
#  include <emscripten.h>
#endif
#include <SDL3/SDL.h>
#include <imgui_impl_sdl3.h>
#include <spdlog/spdlog.h>

#include <format>
#include <iostream>

namespace
{
  std::string get_help_text()
  {
    const auto text = std::format(R"(mswpr
Based on Microsoft (R) Minesweeper
Based on Brightsoft Minesweeper X
Copyright (C) 2003-2017 Curtis Bright
Original by Robert Donner and Curt Johnson

This product is FREEWARE

Version {}
https://github.com/asdor/mswpr/)",
                                  mswpr::get_game_version());
    return text;
  }

  constexpr mswpr::game_difficulty BEGINNER_DIFFICULTY_PRESET{
    .field_width = 8,
    .field_height = 8,
    .mines_count = 10,
  };

  constexpr mswpr::game_difficulty INTERMEDIATE_DIFFICULTY_PRESET{
    .field_width = 16,
    .field_height = 16,
    .mines_count = 40,
  };

  constexpr mswpr::game_difficulty EXPERT_DIFFICULTY_PRESET{
    .field_width = 30,
    .field_height = 16,
    .mines_count = 99,
  };

  constexpr mswpr::game_difficulty get_difficulty(mswpr::menu_clicked_item menu_clicked_item) noexcept
  {
    switch (menu_clicked_item)
    {
    case mswpr::menu_clicked_item::DIFFICULTY_BEGINNER:
      return BEGINNER_DIFFICULTY_PRESET;
    case mswpr::menu_clicked_item::DIFFICULTY_INTERMEDIATE:
      return INTERMEDIATE_DIFFICULTY_PRESET;
    case mswpr::menu_clicked_item::DIFFICULTY_EXPERT:
      return EXPERT_DIFFICULTY_PRESET;
    default:
      std::unreachable();
    }
  }
}  // namespace

namespace mswpr
{
  game_engine::game_engine(const std::string& title) :
    d_renderer(title,
               BEGINNER_DIFFICULTY_PRESET.field_width,
               BEGINNER_DIFFICULTY_PRESET.field_height,
               SDL_WINDOWPOS_CENTERED,
               SDL_WINDOWPOS_CENTERED),
    d_minefield(BEGINNER_DIFFICULTY_PRESET),
    d_face_type(face_type::SMILE_NOT_PRESSED),
    d_counter(BEGINNER_DIFFICULTY_PRESET.mines_count),
    d_state(d_minefield, d_face_type, d_counter, d_timer, d_view_data, spdlog::get("game")),
    d_frame_start_ticks(0),
    d_is_running(true)
  {
  }

  bool game_engine::running() const
  {
    return d_is_running;
  }

  void game_engine::change_difficulty(mswpr::menu_clicked_item menu_clicked_item)
  {
    const mswpr::game_difficulty difficulty = get_difficulty(menu_clicked_item);
    d_minefield = mswpr::minefield(difficulty);
    d_renderer.resize_window(d_minefield.get_width(), d_minefield.get_height());
    d_state.new_game();
  }

  void game_engine::handle_input()
  {
    d_frame_start_ticks = SDL_GetTicks();

    bool is_released = false;
    int key = -1;

    switch (d_renderer.get_menu_clicked_item())
    {
    case mswpr::menu_clicked_item::NEW_GAME:
      d_state.new_game();
      break;
    case mswpr::menu_clicked_item::EXIT:
      d_is_running = false;
      return;
    case mswpr::menu_clicked_item::ABOUT:
      d_renderer.show_modal_window("About mswpr", get_help_text());
      break;
    case mswpr::menu_clicked_item::DIFFICULTY_BEGINNER:
    case mswpr::menu_clicked_item::DIFFICULTY_INTERMEDIATE:
    case mswpr::menu_clicked_item::DIFFICULTY_EXPERT:
      change_difficulty(d_renderer.get_menu_clicked_item());
      break;
    case mswpr::menu_clicked_item::DIFFICULTY_CUSTOM:
      d_renderer.show_modal_window("Custom field", "Not implemented yet.");
      break;
    default:
      break;
    }

    const bool imgui_wants_mouse = ImGui::GetIO().WantCaptureMouse;

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
      ImGui_ImplSDL3_ProcessEvent(&event);
      switch (event.type)
      {
      case SDL_EVENT_KEY_UP:
        is_released = true;
        [[fallthrough]];
      case SDL_EVENT_KEY_DOWN:
        switch (event.key.key)
        {
        case SDLK_F2:
          d_state.new_game();
          return;
        case SDLK_ESCAPE:
          d_is_running = false;
          return;
        default:
          break;
        }
        break;
      case SDL_EVENT_MOUSE_BUTTON_UP:
        if (imgui_wants_mouse)
          break;
        is_released = true;
        [[fallthrough]];
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (imgui_wants_mouse)
          break;
        key = event.button.button;
        break;
      case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        d_is_running = false;
        return;
        break;
      default:
        break;
      }
    }

    process_click(is_released, key);
  }

  void game_engine::process_click(bool is_released, int key)
  {
    float mouse_x_subpixel = 0;
    float mouse_y_subpixel = 0;
    SDL_GetMouseState(&mouse_x_subpixel, &mouse_y_subpixel);

    const int mouse_x = static_cast<int>(mouse_x_subpixel);
    int mouse_y = static_cast<int>(mouse_y_subpixel);
    mouse_y -= mswpr::layout::MENU_BAR_HEIGHT;
    const bool is_left_btn = key == SDL_BUTTON_LEFT;
    const bool is_right_btn = key == SDL_BUTTON_RIGHT;
    if (!(is_left_btn || is_right_btn))
      return;

    if (is_left_btn && d_renderer.is_inside_face(mouse_x, mouse_y))
    {
      d_state.on_left_face_click(is_released);
    }
    else if (d_renderer.is_inside_field(mouse_x, mouse_y))
    {
      const auto x = static_cast<int>((mouse_x - mswpr::layout::BORDER_WIDTH) / mswpr::layout::CELL_WIDTH);
      const auto y = static_cast<int>((mouse_y - mswpr::layout::BOARD_OFFSET_Y) / mswpr::layout::CELL_HEIGHT);
      if (is_left_btn)
      {
        d_state.on_left_field_click(is_released, x, y);
      }
      else if (is_right_btn)
      {
        d_state.on_right_field_click(is_released, x, y);
      }
    }
  }

  void game_engine::render()
  {
    d_renderer.render(d_view_data, d_minefield, d_face_type, d_counter, d_timer);
  }

  void game_engine::update()
  {
    d_timer.update(game_timer::now());
  }

  void game_engine::limit_fps() const
  {
    const auto frame_ticks = static_cast<Uint32>(SDL_GetTicks() - d_frame_start_ticks);

    if (cfg::FRAME_DELAY > frame_ticks)
    {
      SDL_Delay(cfg::FRAME_DELAY - frame_ticks);
    }
  }

  void game_engine::make_tick()
  {
    handle_input();
    update();
    render();
  }

#ifdef __EMSCRIPTEN__
  void game_engine::run_game()
  {
    static constexpr int fps = 0;
    static constexpr bool simulate_infinite_loop = true;

    emscripten_set_main_loop_arg(
      [](void* user_data) {
        auto* engine_ptr = static_cast<mswpr::game_engine*>(user_data);
        try
        {
          engine_ptr->make_tick();
          if (engine_ptr->running())
            return;
        }
        catch (std::exception& e)
        {
          mswpr::game_engine::report_error(e);
        }

        emscripten_cancel_main_loop();
      },
      this,
      fps,
      simulate_infinite_loop);
  }

#else

  void game_engine::run_game()
  {
    while (running())
    {
      make_tick();
      limit_fps();
    }
  }
#endif

  void game_engine::report_error(const std::exception& exception_instance)
  {
    std::cerr << "The game was terminated with exception: " << exception_instance.what() << '\n';
  }
}  // namespace mswpr
