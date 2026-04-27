#ifndef HOSS_APPLICATION_HPP
#define HOSS_APPLICATION_HPP

#include <cstdint>

struct SDL_Window;

namespace hoss {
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

private:
  static void BeginFrame();
  static void EndFrame();
  static void PollEvents(bool& running);

  AppConfig m_config;
  SDL_Window* m_window = nullptr;
  bool m_running = false;
};

} // namespace hoss

#endif // HOSS_APPLICATION_HPP
