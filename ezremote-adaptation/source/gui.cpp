// Dark PKG Installer UI adaptation, 2026-12-02.
// Based on ezRemote Client source/gui.cpp by cy33hc and contributors.
// Distributed under GNU GPL v2; retain upstream copyright and LICENSE.
#include "imgui.h"
#include "windows.h"
#include "gui.h"
#include "SDL2/SDL.h"
#include "imgui_impl_sdl.h"
#include "imgui_impl_sdlrenderer.h"

int gui_mode = GUI_MODE_BROWSER;
namespace GUI {
int RenderLoop(SDL_Renderer *renderer) {
    while (!done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT ||
                (event.type == SDL_CONTROLLERBUTTONDOWN &&
                 event.cbutton.button == SDL_CONTROLLER_BUTTON_START))
                done = true;
        }
        ImGui_ImplSDLRenderer_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        ImVec2 size = ImGui::GetIO().DisplaySize;
        ImDrawList *d = ImGui::GetBackgroundDrawList();
        float x = size.x * .5f, y = size.y * .43f;
        d->AddRectFilled(ImVec2(0,0),size,IM_COL32(16,16,16,255));
        d->AddRect(ImVec2(x-65,y-20),ImVec2(x+65,y+70),IM_COL32(170,170,170,255),8,0,4);
        d->AddLine(ImVec2(x,y-80),ImVec2(x,y+12),IM_COL32(245,197,46,255),12);
        d->AddTriangleFilled(ImVec2(x-28,y-8),ImVec2(x+28,y-8),ImVec2(x,y+25),IM_COL32(245,197,46,255));
        ImFont *font = ImGui::GetFont();
        const char *title = "Dark PKG Installer";
        ImVec2 t = font->CalcTextSizeA(54,10000,0,title);
        d->AddText(font,54,ImVec2(x-t.x/2,y+110),IM_COL32(255,255,255,255),title);
        const char *status = "Conecte pela Dark Store";
        t = font->CalcTextSizeA(28,10000,0,status);
        d->AddText(font,28,ImVec2(x-t.x/2,y+185),IM_COL32(180,180,180,255),status);
        ImGui::Render();
        SDL_SetRenderDrawColor(renderer,16,16,16,255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer_RenderDrawData(ImGui::GetDrawData());
        SDL_RenderPresent(renderer);
    }
    return 0;
}
}
