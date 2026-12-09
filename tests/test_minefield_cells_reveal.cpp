#include "core/game_difficulty.hpp"
#include "core/minefield.hpp"
#include "test_utils/mocked_mines_generator.hpp"

#include <vector>

#include <gtest/gtest.h>

TEST(MinefieldRevealCells, RevealCells)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 2 } });

  const mswpr::game_difficulty difficulty{ .field_width = 3,
                                           .field_height = 3,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(1, 0);

  for (size_t y = 0; y < field.get_height(); ++y)
  {
    for (size_t x = 0; x < field.get_width(); ++x)
    {
      const auto& cell = field[x, y];
      if (cell.is_bomb())
      {
        EXPECT_TRUE(cell.is_closed()) << "at (" << x << ", " << y << ")\n";
      }
      else
      {
        EXPECT_TRUE(cell.is_opened()) << "at (" << x << ", " << y << ")\n";
      }
    }
  }
}

TEST(MinefieldRevealCells, AngleComponent)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 2, 0 }, { 1, 4 } });
  const mswpr::game_difficulty difficulty{ .field_width = 3,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(0, 2);

  for (size_t y = 0; y < field.get_height() - 1; ++y)
  {
    for (size_t x = 0; x < field.get_width(); ++x)
    {
      const auto& cell = field[x, y];
      if (cell.is_bomb())
      {
        EXPECT_TRUE(cell.is_closed()) << "at (" << x << ", " << y << ")\n";
      }
      else
      {
        EXPECT_TRUE(cell.is_opened()) << "at (" << x << ", " << y << ")\n";
      }
    }
  }

  // process last line manually
  EXPECT_TRUE((field[0, 4].is_closed()));
  EXPECT_TRUE((field[1, 4].is_closed()));
  EXPECT_TRUE((field[2, 4].is_closed()));
}

TEST(MinefieldRevealCells, MineInTheMiddleComponent)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 2, 2 } });

  const mswpr::game_difficulty difficulty{ .field_width = 5,
                                           .field_height = 5,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(0, 0);

  for (size_t y = 0; y < field.get_height(); ++y)
  {
    for (size_t x = 0; x < field.get_width(); ++x)
    {
      const auto& cell = field[x, y];
      if (cell.is_bomb())
      {
        EXPECT_TRUE(cell.is_closed()) << "at (" << x << ", " << y << ")\n";
      }
      else
      {
        EXPECT_TRUE(cell.is_opened()) << "at (" << x << ", " << y << ")\n";
      }
    }
  }
}

TEST(MinefieldRevealCells, OneComponentByDiagonal)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({ { 0, 0 }, { 3, 3 } });

  const mswpr::game_difficulty difficulty{ .field_width = 4,
                                           .field_height = 4,
                                           .mines_count = mocked_generator.get_mines_cnt() };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(3, 0);

  for (size_t y = 0; y < field.get_height(); ++y)
  {
    for (size_t x = 0; x < field.get_width(); ++x)
    {
      const auto& cell = field[x, y];
      if (cell.is_bomb())
      {
        EXPECT_TRUE(cell.is_closed()) << "at (" << x << ", " << y << ")\n";
      }
      else
      {
        EXPECT_TRUE(cell.is_opened()) << "at (" << x << ", " << y << ")\n";
      }
    }
  }
}
