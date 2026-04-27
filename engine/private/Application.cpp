#include <hoss/Application.hpp>
#include <hoss/World.hpp>

#include <bgfx/bgfx.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <backends/imgui_impl_sdl3.h>
#include <imgui.h>
#include <spdlog/spdlog.h>

#include "rendering/imgui_impl_bgfx.hpp"

namespace hoss {
static void* GetNativeWindowHandle(SDL_Window* window) {
#if defined(HOSS_PLATFORM_WINDOWS)
  return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#elif defined(HOSS_PLATFORM_MACOS)
  return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr);
#elif defined(HOSS_PLATFORM_LINUX)
  if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "x11") == 0)
    return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                  SDL_PROP_WINDOW_X11_WINDOW_NUMBER, nullptr);

  if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "wayland") == 0)
    return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                  SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER,
                                  nullptr);
#endif
  return nullptr;
}

static void* GetNativeDisplayHandle(SDL_Window* window) {
#if defined(HOSS_PLATFORM_LINUX)
  if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "x11") == 0)
    return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                  SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);

  if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "wayland") == 0)
    return SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                  SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER,
                                  nullptr);
#endif
  return nullptr;
}

static bgfx::NativeWindowHandleType::Enum GetNativeWindowHandleType() {
#if defined(SDL_PLATFORM_LINUX)
  if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "wayland") == 0)
    return bgfx::NativeWindowHandleType::Wayland;
#endif
  return bgfx::NativeWindowHandleType::Default;
}

Application::Application(const AppConfig& config)
    : m_config(config), m_world(std::make_unique<World>()) {}

Application::~Application() { Shutdown(); }

bool Application::Init() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    spdlog::error("SDL_Init failed: {}", SDL_GetError());
    return false;
  }

  m_window =
      SDL_CreateWindow(m_config.title, static_cast<int>(m_config.width),
                       static_cast<int>(m_config.height), SDL_WINDOW_RESIZABLE);

  if (!m_window) {
    spdlog::error("SDL_CreateWindow failed: {}", SDL_GetError());
    SDL_Quit();
    return false;
  }

  spdlog::info("SDL3 window created ({}x{})", m_config.width, m_config.height);

  bgfx::Init init;
  init.type = bgfx::RendererType::Count;

  init.platformData.nwh = GetNativeWindowHandle(m_window);
  init.platformData.ndt = GetNativeDisplayHandle(m_window);
  init.platformData.type = GetNativeWindowHandleType();

  init.resolution.width = m_config.width;
  init.resolution.height = m_config.height;
  init.resolution.reset = BGFX_RESET_VSYNC;

  if (!bgfx::init(init)) {
    spdlog::error("bgfx::init failed");
    SDL_DestroyWindow(m_window);
    SDL_Quit();
    return false;
  }

  spdlog::info("bgfx initialized ({})",
               bgfx::getRendererName(bgfx::getRendererType()));

  bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x1a1a1aff, 1.f,
                     0);
  bgfx::setViewRect(0, 0, 0, static_cast<std::uint16_t>(m_config.width),
                    static_cast<std::uint16_t>(m_config.height));

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

  ImGui::StyleColorsDark();

  if (!ImGui_ImplSDL3_InitForOther(m_window)) {
    spdlog::error("ImGui_ImplSDL3_InitForOther failed");
    return false;
  }

  ImGui_ImplBgfx_Init(255);

  spdlog::info("Dear ImGui initialized");
  spdlog::info("HOSS ready! {} mode", m_config.editor ? "Editor" : "Game");

  m_running = true;
  return true;
}

void Application::Shutdown() {
  if (!m_window)
    return;

  ImGui_ImplBgfx_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  bgfx::shutdown();

  SDL_DestroyWindow(m_window);
  m_window = nullptr;
  SDL_Quit();
}

void Application::PollEvents(bool& running) {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    ImGui_ImplSDL3_ProcessEvent(&event);

    if (event.type == SDL_EVENT_QUIT)
      running = false;

    if (event.type == SDL_EVENT_WINDOW_RESIZED) {
      auto w = static_cast<std::uint16_t>(event.window.data1);
      auto h = static_cast<std::uint16_t>(event.window.data2);
      bgfx::reset(w, h, BGFX_RESET_VSYNC);
      bgfx::setViewRect(0, 0, 0, w, h);
      bgfx::setViewRect(255, 0, 0, w, h);
    }
  }
}

void Application::BeginFrame() {
  const TimePoint now = Clock::now();
  m_dt = std::chrono::duration<float>(now - m_lastFrameTime).count();

  constexpr float MAX_DT = 1.f / 20.f;
  m_dt = std::min(m_dt, MAX_DT);

  ImGui_ImplBgfx_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  bgfx::touch(0);
}

void Application::EndFrame() {
  ImGui::EndFrame();
  ImGui::Render();
  ImGui_ImplBgfx_RenderDrawLists(ImGui::GetDrawData());
  bgfx::frame();
}

void Application::Run() {
  while (m_running) {
    PollEvents(m_running);
    BeginFrame();

    m_world->Update(m_dt);

#ifdef HOSS_DEBUG
    ImGui::ShowDemoWindow();
#endif // HOSS_DEBUG

    EndFrame();
  }
}
} // namespace hoss
