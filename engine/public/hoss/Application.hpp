#ifndef HOSS_APPLICATION_HPP
#define HOSS_APPLICATION_HPP

#include <chrono>
#include <cstdint>
#include <memory>

struct SDL_Window;

namespace hoss {
class World;

struct AppConfig {
  const char* title = "HOSS";
  std::uint32_t width = 1280;
  std::uint32_t height = 720;
  bool editor = false;
};

class Application {
public:
  explicit Application(const AppConfig& config);
  ~Application();

  Application(const Application&) = delete;
  Application& operator=(const Application&) = delete;
  Application(Application&&) = delete;
  Application& operator=(Application&&) = delete;

  bool Init();
  void Run();
  void Shutdown();

  [[nodiscard]] World& GetWorld() { return *m_world; }

private:
  using Clock = std::chrono::steady_clock;
  using TimePoint = std::chrono::time_point<Clock>;

  void BeginFrame();
  static void EndFrame();
  static void PollEvents(bool& running);

  AppConfig m_config;
  SDL_Window* m_window = nullptr;
  bool m_running = false;

  std::unique_ptr<World> m_world;

  TimePoint m_lastFrameTime;
  float m_dt = 0.f;
};

} // namespace hoss

#endif // HOSS_APPLICATION_HPP
