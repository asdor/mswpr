
#include "core/adjacent_cells_iterator.hpp"
#include "core/cell.hpp"
#include "core/game_difficulty.hpp"
#include "core/minefield.hpp"

#include <vector>

#include <gtest/gtest.h>

namespace
{
  struct test_data
  {
    size_t width;
    size_t height;
    mswpr::cell_coord coord;
    std::vector<mswpr::cell_coord> expected_coords;
  };

  class fetch_adjacent_cells_test : public testing::TestWithParam<test_data>
  {
  };

  std::vector<test_data> fetch_adjacent_cells_test_suite()
  {
    static const test_data LEFT_TOP = { .width = 5,
                                        .height = 5,
                                        .coord = { .x = 0, .y = 0 },
                                        .expected_coords = {
                                          { .x = 1, .y = 0 },
                                          { .x = 0, .y = 1 },
                                          { .x = 1, .y = 1 },
                                        } };
    static const test_data RIGHT_TOP = { .width = 5,
                                         .height = 5,
                                         .coord = { .x = 4, .y = 0 },
                                         .expected_coords = {
                                           { .x = 3, .y = 0 },
                                           { .x = 3, .y = 1 },
                                           { .x = 4, .y = 1 },
                                         } };
    static const test_data LEFT_BOTTOM = { .width = 5,
                                           .height = 5,
                                           .coord = { .x = 0, .y = 4 },
                                           .expected_coords = {
                                             { .x = 0, .y = 3 },
                                             { .x = 1, .y = 3 },
                                             { .x = 1, .y = 4 },
                                           } };
    static const test_data RIGHT_BOTTOM = { .width = 5,
                                            .height = 5,
                                            .coord = { .x = 4, .y = 4 },
                                            .expected_coords = {
                                              { .x = 3, .y = 3 },
                                              { .x = 4, .y = 3 },
                                              { .x = 3, .y = 4 },
                                            } };
    static const test_data TOP = { .width = 5,
                                   .height = 5,
                                   .coord = { .x = 2, .y = 0 },
                                   .expected_coords = {
                                     { .x = 1, .y = 0 },
                                     { .x = 3, .y = 0 },
                                     { .x = 1, .y = 1 },
                                     { .x = 2, .y = 1 },
                                     { .x = 3, .y = 1 },
                                   } };
    static const test_data RIGHT = { .width = 5,
                                     .height = 5,
                                     .coord = { .x = 4, .y = 2 },
                                     .expected_coords = {
                                       { .x = 3, .y = 1 },
                                       { .x = 4, .y = 1 },
                                       { .x = 3, .y = 2 },
                                       { .x = 3, .y = 3 },
                                       { .x = 4, .y = 3 },
                                     } };
    static const test_data BOTTOM = { .width = 5,
                                      .height = 5,
                                      .coord = { .x = 2, .y = 4 },
                                      .expected_coords = {
                                        { .x = 1, .y = 3 },
                                        { .x = 2, .y = 3 },
                                        { .x = 3, .y = 3 },
                                        { .x = 1, .y = 4 },
                                        { .x = 3, .y = 4 },
                                      } };
    static const test_data LEFT = { .width = 5,
                                    .height = 5,
                                    .coord = { .x = 0, .y = 2 },
                                    .expected_coords = {
                                      { .x = 0, .y = 1 },
                                      { .x = 1, .y = 1 },
                                      { .x = 1, .y = 2 },
                                      { .x = 0, .y = 3 },
                                      { .x = 1, .y = 3 },
                                    } };
    static const test_data CENTRAL = { .width = 5,
                                       .height = 5,
                                       .coord = { .x = 2, .y = 2 },
                                       .expected_coords = {
                                         { .x = 1, .y = 1 },
                                         { .x = 2, .y = 1 },
                                         { .x = 3, .y = 1 },
                                         { .x = 1, .y = 2 },
                                         { .x = 3, .y = 2 },
                                         { .x = 1, .y = 3 },
                                         { .x = 2, .y = 3 },
                                         { .x = 3, .y = 3 },
                                       } };
    static const test_data SLIM_HORIZONTAL_FIELD = { .width = 3,
                                                     .height = 1,
                                                     .coord = { .x = 1, .y = 0 },
                                                     .expected_coords = {
                                                       { .x = 0, .y = 0 },
                                                       { .x = 2, .y = 0 },
                                                     } };
    static const test_data SLIM_VERTICAL_FIELD = { .width = 1,
                                                   .height = 3,
                                                   .coord = { .x = 0, .y = 1 },
                                                   .expected_coords = {
                                                     { .x = 0, .y = 0 },
                                                     { .x = 0, .y = 2 },
                                                   } };
    static const test_data POINT_LIKE_FIELD = {
      .width = 1, .height = 1, .coord = { .x = 0, .y = 0 }, .expected_coords = {}
    };
    return { LEFT_TOP,
             RIGHT_TOP,
             LEFT_BOTTOM,
             RIGHT_BOTTOM,
             TOP,
             RIGHT,
             BOTTOM,
             LEFT,
             CENTRAL,
             SLIM_HORIZONTAL_FIELD,
             SLIM_VERTICAL_FIELD,
             POINT_LIKE_FIELD };
  }
}  // namespace

TEST_P(fetch_adjacent_cells_test, AdjacentCells)
{
  const auto& params = GetParam();
  const mswpr::minefield field(mswpr::game_difficulty{
    .field_width = params.width,
    .field_height = params.height,
    .mines_count = 0,
  });

  const auto adjacent_coords = mswpr::fetch_adjacent_cells(params.coord, params.width, params.height);
  EXPECT_EQ(adjacent_coords, params.expected_coords);
}

INSTANTIATE_TEST_SUITE_P(AdjacentCellsIterator,
                         fetch_adjacent_cells_test,
                         testing::ValuesIn(fetch_adjacent_cells_test_suite()));
