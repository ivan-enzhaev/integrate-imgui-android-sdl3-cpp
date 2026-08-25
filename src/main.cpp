#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

// Variables to hold interactive state
static float slider_val = 0.5f;
static bool is_green = false;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "1");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("ImGui SDL3 Renderer", 1280, 720,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderVSync(renderer, 1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;

    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();

    float scale = SDL_GetWindowDisplayScale(window);
    if (scale <= 0.0f)
    {
        scale = 1.0f;
    }

    ImGui::GetStyle().ScaleAllSizes(scale);

    ImFontConfig font_cfg;
    font_cfg.SizePixels = 13.0f * scale;
    io.Fonts->AddFontDefault(&font_cfg);

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    ImGui_ImplSDL3_ProcessEvent(event);

    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    float scale = SDL_GetWindowDisplayScale(window);

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(20.0f * scale, 20.0f * scale), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(340.0f * scale, 240.0f * scale), ImGuiCond_FirstUseEver);

    ImGui::Begin("Android Controls");
    ImGui::Text("ImGui scaled for touch screens!");
    ImGui::Text("Current DPI Scale: %.2f", scale);

    // Slider controls the rectangle width multiplier
    ImGui::SliderFloat("Width Ratio", &slider_val, 0.1f, 2.0f);

    // Button toggles rectangle color
    if (ImGui::Button("Toggle Rectangle Color"))
    {
        is_green = !is_green; // Flip color state on tap
    }

    ImGui::Text("Color: %s", is_green ? "GREEN" : "RED");

    ImGui::End();

    // Clear background
    SDL_SetRenderDrawColor(renderer, 38, 43, 51, 255);
    SDL_RenderClear(renderer);

    // Dynamic Rectangle: Width scales according to slider_val (0.1x to 2.0x)
    float base_width = 150.0f * scale;
    SDL_FRect rect1 = {
        50.0f * scale,
        280.0f * scale,
        base_width * slider_val, // Width changes dynamically with slider!
        60.0f * scale
    };

    // Color changes based on button press state
    if (is_green)
    {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Green
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Red
    }
    SDL_RenderFillRect(renderer, &rect1);

    // Render ImGui UI on top
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    if (renderer)
    {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }

    if (window)
    {
        SDL_DestroyWindow(window);
        window = NULL;
    }

    // SDL automatically handles calling SDL_Quit() for you after this returns
}
