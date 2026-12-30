#include "core/cell.hpp"
#include "core/game_view_data.hpp"
#include "core/sprite_selector.hpp"
#include "core/types.hpp"

#include <gtest/gtest.h>

TEST(SpriteSelector, ClosedBomb)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::CLOSED, mswpr::cells_view_mode::AS_PLAYING),
            mswpr::sprite_type::EMPTY_CLOSED);
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::CLOSED, mswpr::cells_view_mode::AS_DEFEAT),
            mswpr::sprite_type::BOMB);
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::CLOSED, mswpr::cells_view_mode::AS_VICTORY),
            mswpr::sprite_type::FLAG);
}

TEST(SpriteSelector, FlaggedBombStaysFlaggedOnEnding)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::FLAGGED, mswpr::cells_view_mode::AS_DEFEAT),
            mswpr::sprite_type::FLAG);
}

TEST(SpriteSelector, DetonatedBombIsRedOnEnding)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::OPENED, mswpr::cells_view_mode::AS_DEFEAT),
            mswpr::sprite_type::BOMB_RED);
}

TEST(SpriteSelector, FlaggedNumber)
{
  const auto value = mswpr::cell_value::EMPTY;
  EXPECT_EQ(mswpr::get_sprite_for_number(mswpr::cell_state::FLAGGED, value, mswpr::cells_view_mode::AS_PLAYING),
            mswpr::sprite_type::FLAG);
  EXPECT_EQ(mswpr::get_sprite_for_number(mswpr::cell_state::FLAGGED, value, mswpr::cells_view_mode::AS_DEFEAT),
            mswpr::sprite_type::BOMB_FAILED);
  EXPECT_EQ(mswpr::get_sprite_for_number(mswpr::cell_state::FLAGGED, value, mswpr::cells_view_mode::AS_VICTORY),
            mswpr::sprite_type::BOMB_FAILED);
}
