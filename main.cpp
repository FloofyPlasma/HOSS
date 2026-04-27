#include <hoss/Application.hpp>

#include <string_view>

int main(int argc, char* argv[]) {
  hoss::AppConfig config{"HOSS", 1280, 720};

#ifdef HOSS_DEBUG
  for (int i = 1; i < argc; ++i) {
    if (std::string_view(argv[i]) == "--editor") {
      config.editor = true;
    }
  }
#else
  (void)argc;
  (void)argv;
#endif

  hoss::Application app(config);

  if (!app.Init()) {
    return 1;
  }

  app.Run();

  return 0;
}
