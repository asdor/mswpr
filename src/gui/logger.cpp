#include "gui/logger.hpp"

#include <SDL3/SDL.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <spdlog/spdlog.h>

#include <filesystem>

namespace
{
  constexpr auto LOGGER_NAMES = { "engine", "game" };
}

mswpr::logging_system::logging_system()
{
  const std::filesystem::path path_to_binary = SDL_GetBasePath();
  const std::filesystem::path log_file = path_to_binary / "mswpr.log";
  for (const auto* const logger_name : LOGGER_NAMES)
  {
#ifdef __EMSCRIPTEN__
    auto logger = spdlog::stdout_logger_st(logger_name);
#else
    auto logger = spdlog::basic_logger_st(logger_name, log_file.string());
#endif
    logger->set_level(spdlog::level::debug);
  }
}
