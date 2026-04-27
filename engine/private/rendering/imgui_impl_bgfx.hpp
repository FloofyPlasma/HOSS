#ifndef HOSS_PRIVATE_RENDERING_IMGUI_IMPL_BGFX_HPP
#define HOSS_PRIVATE_RENDERING_IMGUI_IMPL_BGFX_HPP

// NOLINTBEGIN
void ImGui_ImplBgfx_Init(int view);
void ImGui_ImplBgfx_Shutdown();
void ImGui_ImplBgfx_NewFrame();
void ImGui_ImplBgfx_RenderDrawLists(struct ImDrawData* draw_data);

void ImGui_ImplBgfx_InvalidateDeviceObjects();
bool ImGui_ImplBgfx_CreateDeviceObjects();
// NOLINTEND

#endif // HOSS_PRIVATE_RENDERING_IMGUI_IMPL_BGFX_HPP
