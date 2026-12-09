#include "gui/menu_bar_renderer.hpp"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace
{
  constexpr ImColor WHITE_COLOR{ 255, 255, 255 };
  constexpr ImColor BLACK_COLOR{ 25, 25, 25 };
  constexpr ImColor GRAY_COLOR{ 245, 245, 245 };
}  // namespace

mswpr::menu_bar_renderer::menu_bar_renderer() :
  d_clicked_item(mswpr::menu_clicked_item::NONE),
  d_selected_difficulty(mswpr::menu_clicked_item::DIFFICULTY_BEGINNER)
{
  // set_menu_bar_style();
}

void mswpr::menu_bar_renderer::set_menu_bar_style() const
{
  ImGuiStyle* style = &ImGui::GetStyle();
  style->Colors[ImGuiCol_MenuBarBg] = WHITE_COLOR;
  style->Colors[ImGuiCol_Text] = BLACK_COLOR;
  style->Colors[ImGuiCol_HeaderHovered] = GRAY_COLOR;
  style->Colors[ImGuiCol_PopupBg] = WHITE_COLOR;
  style->WindowBorderSize = 0.0f;
}

int mswpr::menu_bar_renderer::get_menu_bar_height() const
{
  const float menu_bar_frame_height = ImGui::GetFrameHeight();
  return static_cast<int>(menu_bar_frame_height);
}

mswpr::menu_clicked_item mswpr::menu_bar_renderer::get_clicked_item() const
{
  return d_clicked_item;
}

void mswpr::menu_bar_renderer::difficulty_menu_item(std::string_view item_label, mswpr::menu_clicked_item difficulty)
{
  const char* no_shortcut = nullptr;
  if (ImGui::MenuItem(item_label.data(), no_shortcut, d_selected_difficulty == difficulty))
  {
    d_clicked_item = difficulty;
    d_selected_difficulty = d_clicked_item;
  }
}

void mswpr::menu_bar_renderer::draw_menu_bar()
{
  if (ImGui::BeginMainMenuBar())
  {
    if (ImGui::BeginMenu("Game"))
    {
      if (ImGui::MenuItem("New", "F2"))
      {
        d_clicked_item = mswpr::menu_clicked_item::NEW_GAME;
      }

      ImGui::Separator();

      difficulty_menu_item("Beginner", mswpr::menu_clicked_item::DIFFICULTY_BEGINNER);
      difficulty_menu_item("Intermediate", mswpr::menu_clicked_item::DIFFICULTY_INTERMEDIATE);
      difficulty_menu_item("Expert", mswpr::menu_clicked_item::DIFFICULTY_EXPERT);

      if (ImGui::MenuItem("Custom..."))
      {
        d_clicked_item = mswpr::menu_clicked_item::DIFFICULTY_CUSTOM;
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Exit"))
      {
        d_clicked_item = mswpr::menu_clicked_item::EXIT;
      }
      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Help"))
    {
      if (ImGui::MenuItem("About mswpr"))
      {
        d_clicked_item = mswpr::menu_clicked_item::ABOUT;
      }
      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Extras"))
    {
      if (ImGui::MenuItem("Dummy item"))
      {
      }
      ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
  }
}

void mswpr::menu_bar_renderer::draw(mswpr::sdl_renderer_t renderer)
{
  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  d_clicked_item = mswpr::menu_clicked_item::NONE;
  draw_menu_bar();

  ImGui::Render();
  ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer.get());
}
