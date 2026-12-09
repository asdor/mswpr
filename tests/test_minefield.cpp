#include "core/adjacent_cells_iterator.hpp"
#include "core/game_difficulty.hpp"
#include "core/minefield.hpp"
#include "core/mines_generator.hpp"
#include "test_utils/mocked_mines_generator.hpp"

#include <gtest/gtest.h>

TEST(Minefield, MainConstructor)
{
  const mswpr::game_difficulty difficulty{ .field_width = 3, .field_height = 3, .mines_count = 1 };
  const mswpr::minefield field(difficulty);

  for (size_t x = 0; x < field.get_width(); ++x)
  {
    for (size_t y = 0; y < field.get_height(); ++y)
    {
      const auto& cell = field[x, y];
      ASSERT_TRUE(cell.is_closed());
      ASSERT_EQ(field.get_value(x, y), 0);
    }
  }
}

TEST(Minefield, Getters)
{
  const size_t width = 3;
  const size_t height = 5;
  const size_t bomb_cnt = 4;
  const mswpr::game_difficulty difficulty{ .field_width = width, .field_height = height, .mines_count = bomb_cnt };
  const mswpr::minefield field(difficulty);

  EXPECT_EQ(field.get_width(), width);
  EXPECT_EQ(field.get_height(), height);
  EXPECT_EQ(field.get_bomb_cnt(), bomb_cnt);
}

TEST(Minefield, ConstructorWithMines_BombWasPlaced)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 1, 1 } });

  const mswpr::game_difficulty difficulty{ .field_width = 2,
                                           .field_height = 2,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  ASSERT_FALSE((field[0, 0].is_bomb()));
  ASSERT_EQ(field.get_value(0, 0), 1);

  ASSERT_FALSE((field[0, 1].is_bomb()));
  ASSERT_EQ(field.get_value(0, 1), 1);

  ASSERT_FALSE((field[1, 0].is_bomb()));
  ASSERT_EQ(field.get_value(1, 0), 1);

  ASSERT_TRUE((field[1, 1].is_bomb()));
  ASSERT_EQ(field.get_value(1, 1), -1);
}

TEST(Minefield, ConstructorWithMines_AllFieldsAreClosed)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 6, 0 }, { 0, 4 }, { 2, 6 } });

  const mswpr::game_difficulty difficulty{ .field_width = 8,
                                           .field_height = 8,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  for (const auto& cell : field.get_grid())
  {
    ASSERT_TRUE(cell.is_closed());
  }
}

TEST(Minefield, IsClosed)
{
  const mswpr::game_difficulty difficulty{ .field_width = 1, .field_height = 1, .mines_count = 1 };
  const mswpr::minefield field(difficulty);

  const auto cell = field[0, 0];

  ASSERT_TRUE(cell.is_closed());
  ASSERT_FALSE(cell.is_opened());
  ASSERT_FALSE(cell.is_flagged());
  ASSERT_FALSE(cell.is_detonated());
}

// TEST(Minefield, IsOpened)
//{
//  const size_t width = 1;
//  const size_t height = 1;
//  const size_t bomb_cnt = 1;
//  mswpr::minefield field(width, height, bomb_cnt);
//
//  field.open_cell(0, 0);
//
//  ASSERT_FALSE(field.is_closed(0, 0));
//  ASSERT_TRUE(field.is_opened(0, 0));
//  ASSERT_FALSE(field.is_flagged(0, 0));
//  ASSERT_FALSE(field.is_detonated(0, 0));
//}

TEST(Minefield, IsFlagged)
{
  const mswpr::game_difficulty difficulty{ .field_width = 1, .field_height = 1, .mines_count = 1 };
  mswpr::minefield field(difficulty);

  field.toggle_flag(0, 0);
  const auto cell = field[0, 0];

  ASSERT_FALSE(cell.is_closed());
  ASSERT_FALSE(cell.is_opened());
  ASSERT_TRUE(cell.is_flagged());
  ASSERT_FALSE(cell.is_detonated());
}

TEST(Minefield, IsDetonated)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 } });
  const mswpr::game_difficulty difficulty{ .field_width = 1,
                                           .field_height = 1,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);

  field.generate(mocked_generator);

  field.detonate_bomb(0, 0);
  const auto cell = field[0, 0];

  ASSERT_FALSE(cell.is_closed());
  ASSERT_FALSE(cell.is_opened());
  ASSERT_FALSE(cell.is_flagged());
  ASSERT_TRUE(cell.is_detonated());
}

namespace
{
  int get_bombs_count(const mswpr::minefield& field, size_t width, size_t height, size_t x, size_t y)
  {
    const int signed_width = static_cast<int>(width);
    const int signed_height = static_cast<int>(height);

    if (field[x, y].is_bomb())
      return -1;

    int count = 0;
    for (size_t i = 0; i < mswpr::NEIGHBOURS_X_IND.size(); ++i)
    {
      const int i_x = static_cast<int>(x) + mswpr::NEIGHBOURS_X_IND[i];
      const int i_y = static_cast<int>(y) + mswpr::NEIGHBOURS_Y_IND[i];
      if (i_x >= 0 && i_x < signed_width && i_y >= 0 && i_y < signed_height && field[i_x, i_y].is_bomb())
        ++count;
    }

    return count;
  }
}  // namespace

TEST(Minefield, MinesCountAroundCell)
{
  const mswpr::unit_tests::mocked_generator mocked_generator(
    { { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 4, 2 }, { 5, 3 }, { 4, 4 }, { 5, 4 }, { 6, 5 }, { 1, 7 } });
  const mswpr::game_difficulty difficulty{ .field_width = 8,
                                           .field_height = 8,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);

  field.generate(mocked_generator);

  const auto width = field.get_width();
  const auto height = field.get_height();
  for (size_t x = 0; x < width; ++x)
  {
    for (size_t y = 0; y < height; ++y)
    {
      ASSERT_EQ(field.get_value(x, y), get_bombs_count(field, width, height, x, y));
    }
  }
}

TEST(Minefield, Reset)
{
  const mswpr::game_difficulty difficulty{ .field_width = 5, .field_height = 5, .mines_count = 1 };
  mswpr::minefield field(difficulty);

  const size_t x = 0;
  const size_t y = 0;

  const auto& cell = field[x, y];
  field.toggle_flag(x, y);
  EXPECT_TRUE(cell.is_flagged());

  field.reset();
  EXPECT_FALSE(cell.is_flagged());
}

TEST(Minefield, IsDeminied)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 } });
  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  const size_t x = 2;
  const size_t y = 2;

  EXPECT_FALSE(field.is_deminied());
  field.reveal_closed(x, y);
  EXPECT_TRUE(field.is_deminied());

  field.reset();
  EXPECT_FALSE(field.is_deminied());
}

TEST(Minefield, FlagBombs)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 1 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  EXPECT_FALSE((field[0, 0].is_flagged()));
  EXPECT_FALSE((field[3, 1].is_flagged()));
  field.flag_bombs();
  EXPECT_TRUE((field[0, 0].is_flagged()));
  EXPECT_TRUE((field[3, 1].is_flagged()));
}

TEST(Minefield, FlagBombs_DoNotTouchAlreadyFlagged)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 1 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.toggle_flag(0, 0);
  EXPECT_TRUE((field[0, 0].is_flagged()));
  EXPECT_FALSE((field[3, 1].is_flagged()));
  field.flag_bombs();
  EXPECT_TRUE((field[0, 0].is_flagged()));
  EXPECT_TRUE((field[3, 1].is_flagged()));
}

TEST(Minefield, RevealBombs)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 1 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  EXPECT_FALSE((field[0, 0].is_not_flagged_bomb()));
  EXPECT_FALSE((field[3, 1].is_not_flagged_bomb()));
  field.reveal_bombs();
  EXPECT_TRUE((field[0, 0].is_not_flagged_bomb()));
  EXPECT_TRUE((field[3, 1].is_not_flagged_bomb()));
}

TEST(Minefield, RevealBombs_SomeBombsAreFlagged)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 1 }, { 4, 2 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.toggle_flag(4, 2);
  EXPECT_FALSE((field[0, 0].is_not_flagged_bomb()));
  EXPECT_FALSE((field[3, 1].is_not_flagged_bomb()));
  EXPECT_TRUE((field[4, 2].is_flagged()));
  field.reveal_bombs();
  EXPECT_TRUE((field[0, 0].is_not_flagged_bomb()));
  EXPECT_TRUE((field[3, 1].is_not_flagged_bomb()));
  EXPECT_TRUE((field[4, 2].is_flagged()));
}

TEST(Minefield, RevealBombs_DoNotTouchDetonatedBomb)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 1 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.detonate_bomb(0, 0);
  EXPECT_TRUE((field[0, 0].is_detonated()));
  EXPECT_FALSE((field[3, 1].is_not_flagged_bomb()));
  field.reveal_bombs();
  EXPECT_TRUE((field[0, 0].is_detonated()));
  EXPECT_TRUE((field[3, 1].is_not_flagged_bomb()));
}
