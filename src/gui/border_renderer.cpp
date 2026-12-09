#include "gui/border_renderer.hpp"
#include "core/game_config.hpp"

#include <SDL3/SDL_rect.h>

mswpr::border_renderer::border_renderer(mswpr::texture_manager& i_texture_manager,
                                        size_t i_field_width,
                                        size_t i_field_height) :
  d_texture_manager(i_texture_manager),
  d_field_width(i_field_width),
  d_field_height(i_field_height)
{
}

void mswpr::border_renderer::draw()
{
  using enum mswpr::border_type;

  const auto hud_inner_height = 2 * mswpr::layout::COUNTER_OFFSET_Y + mswpr::layout::COUNTER_HEIGHT;
  const auto field_height_px = mswpr::layout::CELL_HEIGHT * d_field_height;

  size_t row_y_pos = 0;
  size_t row_height = mswpr::layout::BORDER_HEIGHT_TOP;
  draw_row(row_y_pos, row_height, TOP_LEFT, HUD_TOP, TOP_RIGHT);

  row_y_pos += row_height;
  row_height = hud_inner_height;
  draw_row(row_y_pos, row_height, HUD_LEFT, std::nullopt, HUD_RIGHT);

  row_y_pos += row_height;
  row_height = mswpr::layout::DIVIDER_HEIGHT;
  draw_row(row_y_pos, row_height, DIVIDER_LEFT, DIVIDER_MIDDLE, DIVIDER_RIGHT);

  row_y_pos += row_height;
  row_height = field_height_px;
  draw_row(row_y_pos, row_height, FIELD_LEFT, std::nullopt, FIELD_RIGHT);

  row_y_pos += row_height;
  draw_row(row_y_pos, mswpr::layout::BORDER_HEIGHT_BOTTOM, BOTTOM_LEFT, FIELD_BOTTOM, BOTTOM_RIGHT);
}

void mswpr::border_renderer::draw_row(std::size_t i_row_y_pos,
                                      std::size_t i_row_height,
                                      mswpr::border_type i_left_segment,
                                      std::optional<mswpr::border_type> i_middle_segment,
                                      mswpr::border_type i_right_segment)
{
  const auto row_y_pos_int = static_cast<int>(i_row_y_pos);
  const auto row_height_int = static_cast<int>(i_row_height);

  const SDL_Rect left_rect = { .x = 0, .y = row_y_pos_int, .w = mswpr::layout::BORDER_WIDTH, .h = row_height_int };
  d_texture_manager.draw(i_left_segment, left_rect);

  const int field_width_px = static_cast<int>(mswpr::layout::CELL_WIDTH * d_field_width);

  if (i_middle_segment)
  {
    const SDL_Rect middle_rect = {
      .x = mswpr::layout::BORDER_WIDTH, .y = row_y_pos_int, .w = field_width_px, .h = row_height_int
    };
    d_texture_manager.draw(*i_middle_segment, middle_rect);
  }

  const int right_segment_x = left_rect.w + field_width_px;
  const SDL_Rect right_rect = {
    .x = right_segment_x, .y = row_y_pos_int, .w = mswpr::layout::BORDER_WIDTH, .h = row_height_int
  };
  d_texture_manager.draw(i_right_segment, right_rect);
}
