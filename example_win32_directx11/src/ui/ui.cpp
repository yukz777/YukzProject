#include "ui.hpp"
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include <src/Overlay/Overlay.hpp>
#include <src/Globals.hpp>
#include <src/Fonts/FontInter.hpp>
#include <imgui_internal.h>
#include <src/Fonts/FontAwesome.hpp>
#include <src/Fonts/Fonts.hpp>
#include <thread>
#include <Auth/auth.hpp>
#define CURL_STATICLIB
#include "Auth/Curl/curl.h"
#include "src\Fonts\Fonts.hpp"
#include <FontAwesome6.hpp>
#include "Logo.hpp"
#include <lmcons.h>
#include <EspLines/Memory/NashMem.hpp>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

MemoryNash mem;

static inline ImVec2 Size = ImVec2(640, 440);

int CurrentTab = 2;

char Username[255] = "";
char Password[255] = "";
char Key[255] = "";
char Gmail[255] = "";

ImFont* InterBlack = nullptr;
ImFont* InterBold = nullptr;
ImFont* InterBold12 = nullptr;
ImFont* InterExtraBold = nullptr;
ImFont* InterExtraLight = nullptr;
ImFont* InterLight = nullptr;
ImFont* InterMedium = nullptr;
ImFont* InterRegular = nullptr;
ImFont* InterSemiBold = nullptr;
ImFont* InterThin = nullptr;

ImFont* FontAwesomeRegular = nullptr;
ImFont* FontAwesomeSolid = nullptr;
ImFont* FontAwesomeSolid14 = nullptr;
ImFont* FontAwesomeBrands = nullptr;

//Data
static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;

HWND hwnd = nullptr;

ID3D11ShaderResourceView* Logo = nullptr;

std::string GetUsername()
{
    char username[UNLEN + 1];
    DWORD username_len = UNLEN + 1;
    if (GetUserNameA(username, &username_len))
        return std::string(username);
    return "Unknown";
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
namespace FWork {
    void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext) {
        hWindow = Window;
        IDevice = Device;
        g_pd3dDevice = Device;
        g_pd3dDeviceContext = DeviceContext;

        ImGui::CreateContext();
        ImGui_ImplWin32_Init(hWindow);
        ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

        ImGuiIO& io = ImGui::GetIO();
        InterBlack = io.Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 14);
        InterBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 16);
        InterBold12 = io.Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 12);
        InterExtraBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterExtraBold_compressed_data, InterExtraBold_compressed_size, 14);
        InterExtraLight = io.Fonts->AddFontFromMemoryCompressedTTF(InterExtraLight_compressed_data, InterExtraLight_compressed_size, 14);
        InterLight = io.Fonts->AddFontFromMemoryCompressedTTF(InterLight_compressed_data, InterLight_compressed_size, 16);
        InterMedium = io.Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 16);
        InterRegular = io.Fonts->AddFontFromMemoryCompressedTTF(InterRegular_compressed_data, InterRegular_compressed_size, 16);
        InterSemiBold = io.Fonts->AddFontFromMemoryCompressedTTF(InterSemiBold_compressed_data, InterSemiBold_compressed_size, 16);
        InterThin = io.Fonts->AddFontFromMemoryCompressedTTF(InterThin_compressed_data, InterThin_compressed_size, 14);

        ImFontConfig FontAwesomeConfig;
        static const ImWchar FontAwesomeRanges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
        static const ImWchar FontAwesomeRangesBrands[] = { ICON_MIN_FAB, ICON_MAX_FAB, 0 };

        FontAwesomeRegular = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Regular_compressed_data, FontAwesome6Regular_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid14 = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 14.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeBrands = io.Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Brands_compressed_data, FontAwesome6Brands_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRangesBrands);

        Fonts::Initialize(IDevice);
        D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, LogoBytes, sizeof(LogoBytes), NULL, NULL, &Logo, NULL);

        // Tenta iniciar a API assim que carrega
        g_Api.setup();

        InitializeMenu();
    }

    void Interface::InitializeMenu() {
        bIsMenuOpen = true;
        SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT);
        SetForegroundWindow(hWindow);
        SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
    }

    void Interface::UpdateStyle() {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        ImGuiStyle* Style = &ImGui::GetStyle();
        Style->AntiAliasedLines = true;
        Style->AntiAliasedLinesUseTex = true;
        Style->AntiAliasedFill = true;
        io.IniFilename = nullptr;
        io.LogFilename = nullptr;

        Style->WindowRounding = 7;
        Style->WindowBorderSize = 1;
        Style->WindowPadding = ImVec2(0, 0);
        Style->WindowShadowSize = 0;
        Style->ScrollbarSize = 8;

        Style->Colors[ImGuiCol_Separator] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_SeparatorActive] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_SeparatorHovered] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGrip] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGripActive] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGripHovered] = ImColor(0, 0, 0, 0);

        Style->Colors[ImGuiCol_WindowBg] = ImColor(12, 12, 12);
        Style->Colors[ImGuiCol_ChildBg] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_Border] = ImColor(23, 24, 25);
        Style->Colors[ImGuiCol_Text] = ImColor(1.f, 1.f, 1.f, 0.8f);
        Style->Colors[ImGuiCol_TextSelectedBg] = ImColor(29, 196, 88, 100);
    }

    void Interface::RenderGui()
    {
        if (!bIsMenuOpen) return;

        static float AnimaTab = 0.f;
        static int LastCurrentTab = 0;

        if (LastCurrentTab != CurrentTab)
        {
            AnimaTab = (LastCurrentTab > CurrentTab) ? -460.f : 460.f;
            LastCurrentTab = CurrentTab;
        }
        AnimaTab = ImLerp(AnimaTab, 0.f, 6.f * ImGui::GetIO().DeltaTime);

        ImGui::SetNextWindowSize(ImVec2(640, 440));
        ImGui::Begin("Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        {
            ImDrawList* DrawList = ImGui::GetWindowDrawList();
            ImVec2 Pos = ImGui::GetWindowPos();
            ImVec2 Size = ImGui::GetWindowSize();

            static int LastCurrentSub = 0;
            static int CurrentSub = 0;
            static float Anima = 0.f;

            if (LastCurrentSub != CurrentSub)
            {
                Anima = (LastCurrentSub > CurrentSub) ? -460.f : 460.f;
                LastCurrentSub = CurrentSub;
            }
            Anima = ImLerp(Anima, 0.f, 6.f * ImGui::GetIO().DeltaTime);

            if (CurrentTab == 0) // --- LOGIN / REGISTRO ---
            {
                ImVec2 childSize = ImVec2(Size.x, Size.y);
                ImVec2 childPos = ImVec2((Size.x - childSize.x) * 0.5f, (Size.y - childSize.y) * 0.5f);

                ImGui::SetCursorPos(childPos);
                ImGui::BeginChild("LoginChild", childSize, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                {
                    ImVec2 childInnerSize = ImGui::GetWindowSize();
                    float centerX = (childInnerSize.x - 285) * 0.5f;

                    float logoY = 30.0f;
                    float botoesY = 140.0f;
                    float inputsY = 180.0f;

                    ImVec2 childPosScreen = ImGui::GetCursorScreenPos();
                    ImVec2 imageSize = ImVec2(100, 100);
                    ImVec2 imagePos = ImVec2(childPosScreen.x + (childInnerSize.x - imageSize.x) * 0.5f, childPosScreen.y + logoY);

                    DrawList->AddImage(Logo, imagePos, imagePos + imageSize, ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, (int)(ImGui::GetStyle().Alpha * 255)));

                    static std::string statusMessage = "";
                    static bool isSuccess = false;

                    // --- ABAS ---
                    ImGui::SetCursorPos({ centerX, botoesY });
                    ImGui::BeginGroup();
                    {
                        ImGui::PushStyleColor(ImGuiCol_Button, CurrentSub == 0 ? ImVec4(0.11f, 0.76f, 0.34f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
                        if (ImGui::Button("Entrar", ImVec2(140, 30))) { CurrentSub = 0; statusMessage = ""; }
                        ImGui::PopStyleColor();

                        ImGui::SameLine();

                        ImGui::PushStyleColor(ImGuiCol_Button, CurrentSub == 1 ? ImVec4(0.11f, 0.76f, 0.34f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
                        if (ImGui::Button("Registrar", ImVec2(140, 30))) { CurrentSub = 1; statusMessage = ""; }
                        ImGui::PopStyleColor();
                    }
                    ImGui::EndGroup();

                    // --- LOGIN ---
                    if (CurrentSub == 0)
                    {
                        ImGui::SetCursorPos({ centerX + Anima, inputsY });
                        ImGui::InputTextEx("##Username", "Usuario", g_Globals.General.Username, IM_ARRAYSIZE(g_Globals.General.Username), ImVec2(285, 35), ImGuiInputTextFlags_None);

                        ImGui::SetCursorPos({ centerX + Anima, inputsY + 45 });
                        ImGui::InputTextEx("##Password", "Senha", g_Globals.General.Password, IM_ARRAYSIZE(g_Globals.General.Password), ImVec2(285, 35), ImGuiInputTextFlags_Password);

                        ImGui::SetCursorPos({ centerX + Anima, inputsY + 95 });

                        if (ImGui::Button("Login", ImVec2(285, 40))) {
                            bool ready = true;
                            // 1. Tenta inicializar. Se falhar, mostra o erro do setup e NÃO tenta logar.
                            if (!g_Api.is_session_initialized()) {
                                std::string setupRes = g_Api.setup();
                                if (setupRes != "success") {
                                    statusMessage = "Erro Setup: " + setupRes;
                                    isSuccess = false;
                                    ready = false;
                                }
                            }

                            // 2. Se a sessão estiver OK, tenta logar.
                            if (ready) {
                                std::string result = g_Api.Login(g_Globals.General.Username, g_Globals.General.Password);
                                if (result == "success" || g_Api.response.success) {
                                    CurrentTab = 2;
                                }
                                else {
                                    statusMessage = result;
                                    isSuccess = false;
                                }
                            }
                        }
                    }
                    // --- REGISTRO ---
                    else if (CurrentSub == 1)
                    {
                        ImGui::SetCursorPos({ centerX + Anima, inputsY });
                        ImGui::InputTextEx("##RegUsername", "Novo Usuario", g_Globals.General.Username, IM_ARRAYSIZE(g_Globals.General.Username), ImVec2(285, 35), ImGuiInputTextFlags_None);

                        ImGui::SetCursorPos({ centerX + Anima, inputsY + 45 });
                        ImGui::InputTextEx("##RegPassword", "Nova Senha", g_Globals.General.Password, IM_ARRAYSIZE(g_Globals.General.Password), ImVec2(285, 35), ImGuiInputTextFlags_Password);

                        ImGui::SetCursorPos({ centerX + Anima, inputsY + 90 });
                        ImGui::InputTextEx("##RegKey", "Licenca (Key)", Key, IM_ARRAYSIZE(Key), ImVec2(285, 35), ImGuiInputTextFlags_None);

                        ImGui::SetCursorPos({ centerX + Anima, inputsY + 135 });

                        if (ImGui::Button("Registrar Key", ImVec2(285, 40))) {
                            bool ready = true;
                            if (!g_Api.is_session_initialized()) {
                                std::string setupRes = g_Api.setup();
                                if (setupRes != "success") {
                                    statusMessage = "Erro Setup: " + setupRes;
                                    isSuccess = false;
                                    ready = false;
                                }
                            }

                            if (ready) {
                                std::string result = g_Api.Register_key(g_Globals.General.Username, g_Globals.General.Password, Key);
                                if (result == "success" || g_Api.response.success) {
                                    statusMessage = "Registrado! Logando...";
                                    isSuccess = true;
                                    if (g_Api.Login(g_Globals.General.Username, g_Globals.General.Password) == "success") {
                                        CurrentTab = 2;
                                    }
                                }
                                else {
                                    statusMessage = result;
                                    isSuccess = false;
                                }
                            }
                        }
                    }

                    // Mensagens de Erro
                    if (!statusMessage.empty()) {
                        float msgY = inputsY + (CurrentSub == 0 ? 145 : 185);
                        ImGui::PushStyleColor(ImGuiCol_Text, isSuccess ? ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1));
                        float textWidth = ImGui::CalcTextSize(statusMessage.c_str()).x;
                        // Centralização simples
                        float finalX = centerX + Anima + (285 - textWidth) * 0.5f;
                        if (finalX < centerX) finalX = centerX;
                        ImGui::SetCursorPos({ finalX, msgY });
                        ImGui::Text("%s", statusMessage.c_str());
                        ImGui::PopStyleColor();
                    }
                }
                ImGui::EndChild();
            }
            else // --- MENU PRINCIPAL ---
            {
                DrawList->AddRectFilled(Pos, Pos + ImVec2(Size.x / 3.5f, Size.y), ImColor(16, 16, 16, (int)(ImGui::GetStyle().Alpha * 255)), ImGui::GetStyle().WindowRounding, ImDrawFlags_RoundCornersLeft);
                DrawList->AddLine(Pos + ImVec2(Size.x / 3.5f, 0), Pos + ImVec2(Size.x / 3.5f, Size.y), ImGui::GetColorU32(ImGuiCol_Border));

                DrawList->AddShadowCircle(Pos + ImVec2(30, Size.y - 30), 18, ImColor(116, 116, 116, (int)(ImGui::GetStyle().Alpha * 255)), 15, ImVec2(0, 0));
                DrawList->AddCircle(Pos + ImVec2(30, Size.y - 30), 18, ImGui::GetColorU32(ImGuiCol_Border), 360, 2);

                ImGui::PushFont(InterMedium);
                std::string username = GetUsername();
                ImVec2 text_size = ImGui::CalcTextSize(username.c_str());
                DrawList->AddText(Pos + ImVec2(56, Size.y - 30 - text_size.y), ImColor(255, 255, 255, (int)(ImGui::GetStyle().Alpha * 255)), username.c_str());
                ImGui::PopFont();

                ImGui::PushFont(InterRegular);
                std::string expiry_text = "v 1.3.7";
                DrawList->AddText(Pos + ImVec2(56, Size.y - 30), ImColor(112, 112, 121, (int)(ImGui::GetStyle().Alpha * 255)), expiry_text.c_str());
                ImGui::PopFont();

                float scale = g_Globals.Visuals.LogoScale;
                ImVec2 logoSize(100.0f * scale, 100.0f * scale);
                ImVec2 sidebarSize(Size.x / 3.5f, Size.y);
                ImVec2 topLeft(Pos.x + (sidebarSize.x - logoSize.x) * 0.5f, Pos.y + (60.0f - logoSize.y) * 0.5f + 10.0f);
                ImVec2 bottomRight = topLeft + logoSize;
                DrawList->AddImage(Logo, topLeft, bottomRight, ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255, (int)(ImGui::GetStyle().Alpha * 255)));

                DrawList->AddLine(Pos + ImVec2(0, Size.y - 60), Pos + ImVec2(Size.x / 3.5f, Size.y - 60), ImGui::GetColorU32(ImGuiCol_Border));

                ImGui::BeginChild("LeftChild", ImVec2(Size.x / 3.5f, Size.y));
                {
                    ImGui::SetCursorPos(ImVec2(20, Size.y / 7.0f + 10));
                    ImGui::BeginGroup();
                    {
                        ImGui::PushFont(InterBold);
                        ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.2f * ImGui::GetStyle().Alpha), "Combat");
                        ImGui::PopFont();

                        if (ImGui::Tab("Aimbot", ICON_FA_COMPUTER_MOUSE, CurrentTab == 2)) CurrentTab = 2;

                        ImGui::PushFont(InterBold);
                        ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.2f * ImGui::GetStyle().Alpha), "Visuals");
                        ImGui::PopFont();

                        if (ImGui::Tab("World", ICON_FA_GLOBE, CurrentTab == 3)) CurrentTab = 3;

                        ImGui::PushFont(InterBold);
                        ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.2f * ImGui::GetStyle().Alpha), "Exploits's");
                        ImGui::PopFont();

                        if (ImGui::Tab("Memory", ICON_FA_MEMORY, CurrentTab == 4)) CurrentTab = 4;

                        ImGui::PushFont(InterBold);
                        ImGui::TextColored(ImColor(1.f, 1.f, 1.f, 0.2f * ImGui::GetStyle().Alpha), "Others");
                        ImGui::PopFont();

                        if (ImGui::Tab("Misc", ICON_FA_LAYER_GROUP, CurrentTab == 5)) CurrentTab = 5;
                        if (ImGui::Tab("Configs", ICON_FA_FILE, CurrentTab == 6)) CurrentTab = 6;
                    }
                    ImGui::EndGroup();
                }
                ImGui::EndChild();

                ImGui::SetCursorPos(ImVec2(Size.x / 3.5f, AnimaTab));
                ImGui::BeginChild("MainChild", ImVec2(Size.x - (Size.x / 3.5f), Size.y), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                {
                    if (CurrentTab == 2)
                    {
                        ImGui::TabHeader("LegitBotHeader", &CurrentSub, { "Combat", "Others" }, CurrentTab);
                        ImGui::SetCursorPos(ImVec2(Anima, 85));
                        ImGui::BeginChild("Aimbot");
                        {
                            if (CurrentSub == 0)
                            {
                                ImGui::SetCursorPos(ImVec2(20, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("General", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                    {
                                        ImGui::Checkbox("Aimbot Legit", &g_Globals.AimBot.Enabled);
                                        ImGui::Checkbox("Aimbot Rage", &g_Globals.AimBot.AimShoulder);
                                        ImGui::KeyBind("KeyBind", &g_Globals.AimBot.AimbotBind, 0);
                                        ImGui::Checkbox("Ignore Knocked", &g_Globals.AimBot.IgnoreKnocked);
                                        ImGui::Checkbox("Ignore Bots", &g_Globals.AimBot.IgnoreBots);
                                        ImGui::Checkbox("Enable Fov", &g_Globals.Misc.ShowAimbotFov);
                                    }
                                    ImGui::EndCustomChild();
                                    ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Settings", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                        {
                                            ImGui::SliderInt("Field of View", &g_Globals.AimBot.DistanceAim, 0, 360, "%d");
                                            ImGui::SliderInt("Max Distance", &g_Globals.AimBot.Fov, 0, 200, "%dm");
                                            ImGui::SliderInt("Chest Rate ( ms )", &g_Globals.AimBot.UpdateInterval, 0, 500, "%dms");
                                            ImGui::ColorEdit4("Fov Filled Color", g_Globals.AimBot.Fillcolor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Fov Color", g_Globals.Misc.AimbotFovColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        }
                                        ImGui::EndCustomChild();
                                    }
                                    ImGui::EndGroup();
                                }
                                ImGui::EndGroup();
                            }
                            else if (CurrentSub == 1)
                            {
                                ImGui::SetCursorPos(ImVec2(20, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("General", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 130));
                                    {
                                        ImGui::CheckboxRisk("Magnet", &g_Globals.Exploits.UpPlayer);
                                        ImGui::KeyBind("Magnet KeyBind", &g_Globals.Exploits.UpPlayerBind, 0);
                                        
                                    }
                                   
                                    
                                    ImGui::EndCustomChild();
                                }
                                ImGui::EndGroup();
                                ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                ImGui::BeginGroup();
                                {
                                   
                                }
                                ImGui::EndGroup();
                            }
                        }
                        ImGui::EndChild();
                    }
                    else if (CurrentTab == 3)
                    {
                        ImGui::TabHeader("WorldHeader", &CurrentSub, { "World", "Colors" }, CurrentTab);
                        ImGui::SetCursorPos(ImVec2(Anima, 85));
                        ImGui::BeginChild("World");
                        {
                            if (CurrentSub == 0)
                            {
                                ImGui::SetCursorPos(ImVec2(20, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("General", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                    {
                                        ImGui::Checkbox("Enable Esp", &g_Globals.Visuals.Enable);
                                        ImGui::Checkbox("Enable Observe Esp", &g_Globals.Visuals.Observe);
                                        ImGui::Checkbox("Enable Watermark", &g_Globals.Visuals.Watermark);
                                        ImGui::Checkbox("Enable Enemies", &g_Globals.Visuals.Enemy);
                                        ImGui::Checkbox("Esp Weapons Text", &g_Globals.Visuals.ESPWeapon);
                                        ImGui::Checkbox("Esp Weapons Icon", &g_Globals.Visuals.ESPWeaponIcon);
                                        ImGui::Checkbox("Esp Lines", &g_Globals.Visuals.Lines);
                                        ImGui::Checkbox("Enable Health Bar", &g_Globals.Visuals.HealthBar);
                                        ImGui::Checkbox("Health Text", &g_Globals.Visuals.ESPHealthTEXT);
                                        ImGui::Checkbox("Enable Box", &g_Globals.Visuals.Box);
                                        ImGui::Checkbox("Enable FilledBox", &g_Globals.Visuals.FilledBox);
                                        ImGui::Checkbox("Enable Name", &g_Globals.Visuals.Name);
                                        ImGui::Checkbox("Enable Distance", &g_Globals.Visuals.Distance);
                                        ImGui::Checkbox("Enable Skeleton", &g_Globals.Visuals.Skeleton);
                                    }
                                    ImGui::EndCustomChild();
                                    ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Settings", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                        {
                                            ImGui::Combo("Lines Position", &g_Globals.Visuals.EspLines, "None\0Top\0Bottom\0");
                                            ImGui::Combo("Health Position", &g_Globals.Visuals.players_healthbar, "None\0Left\0Right\0Top\0Bottom");
                                            ImGui::Combo("Box Style", &g_Globals.Visuals.players_box, "None\0Full\0Cornered\0");
                                            ImGui::SliderFloat("Text Size", &g_Globals.Visuals.TextSize, 0.0f, 20.0f, "%.1f");
                                            ImGui::SliderFloat("Thickness", &g_Globals.Visuals.Thickness, 0.1f, 3.0f, "%.1f");
                                            ImGui::SliderInt("Render Distance", &g_Globals.Visuals.DistanceEsp, 0, 250, "%dms");
                                        }
                                        ImGui::EndCustomChild();
                                    }
                                    ImGui::EndGroup();
                                }
                                ImGui::EndGroup();
                            }
                            else if (CurrentSub == 1)
                            {
                                ImGui::SetCursorPos(ImVec2(20, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("Primary", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                    {
                                        ImGui::ColorEdit4("Name Color", g_Globals.Visuals.NameColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        ImGui::ColorEdit4("Distance Color", g_Globals.Visuals.DistColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        ImGui::ColorEdit4("Skeleleton Color", g_Globals.Visuals.SkeletonColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        ImGui::ColorEdit4("Box Color", g_Globals.Visuals.BoxColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        ImGui::ColorEdit4("Lines Color", g_Globals.Visuals.LinesColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        ImGui::ColorEdit4("Health Color", g_Globals.Visuals.texthColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                    }
                                    ImGui::EndCustomChild();
                                    ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Secondary", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                        {
                                            ImGui::ColorEdit4("Enemies Detected Color", g_Globals.Visuals.EnemyColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Watermark Color", g_Globals.Visuals.WatermarkColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Enemies Knocked Color", g_Globals.Visuals.WatermarkColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Weapons Text Color", g_Globals.Visuals.ESPWeaponColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Filled Box Color", g_Globals.Visuals.Filledboxcolor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Target Color", g_Globals.Visuals.AlvoColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        }
                                        ImGui::EndCustomChild();
                                    }
                                    ImGui::EndGroup();
                                }
                                ImGui::EndGroup();
                            }
                        }
                        ImGui::EndChild();
                    }
                    else if (CurrentTab == 4)
                    {
                        ImGui::SetCursorPos(ImVec2(20, 35));
                        ImGui::SearchBar("SearchBar", ImVec2(250, 35));
                        ImGui::SetCursorPos(ImVec2(Anima, 85));
                        ImGui::BeginChild("Exploits");
                        {
                            ImGui::SetCursorPos(ImVec2(20, 0));
                            ImGui::BeginGroup();
                            {
                                ImGui::CustomChild("Exploits", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                {
                                    
                                    
                                    ImGui::Checkbox("Under LocalPlayer", &g_Globals.Exploits.DownLocalPlayer);
                                    ImGui::KeyBind("KeyUnderLocal", &g_Globals.Exploits.DownLocalPlayerBind, 0);
                                    ImGui::Checkbox("Telekill (8m)", &g_Globals.Exploits.TeleKill);
                                    ImGui::KeyBind("KeyTelekill", &g_Globals.Exploits.TeleKillBind, 0);
                                    
                                }
                                ImGui::EndCustomChild();
                                ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("Memory", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                    {
                                        ImGui::Text("Coming Soon!");
                                    }
                                    ImGui::EndCustomChild();
                                }
                                ImGui::EndGroup();
                            }
                            ImGui::EndGroup();
                        }
                    }
                    else if (CurrentTab == 5)
                    {
                        ImGui::SetCursorPos(ImVec2(20, 35));
                        ImGui::SearchBar("SearchBar", ImVec2(250, 35));
                        ImGui::SetCursorPos(ImVec2(Anima, 85));
                        ImGui::BeginChild("Misc");
                        {
                            ImGui::SetCursorPos(ImVec2(20, 0));
                            ImGui::BeginGroup();
                            {
                                ImGui::CustomChild("Settings", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                {
                                    ImGui::Checkbox("Stream Mode", &g_Globals.General.Capture);
                                    static const char* priority_items[] = { "High", "Normal", "Low" };
                                    static int current_priority = static_cast<int>(g_Globals.Silent.HitBox);
                                    if (ImGui::Combo("Process Priority", &current_priority, priority_items, IM_ARRAYSIZE(priority_items))) {
                                        g_Globals.General.Priority = static_cast<Config::Priority>(current_priority);
                                        HANDLE hProcess = GetCurrentProcess();
                                        DWORD priorityClass = NORMAL_PRIORITY_CLASS;
                                        switch (current_priority) {
                                        case 0: priorityClass = HIGH_PRIORITY_CLASS; break;
                                        case 1: priorityClass = NORMAL_PRIORITY_CLASS; break;
                                        case 2: priorityClass = IDLE_PRIORITY_CLASS; break;
                                        }
                                        if (!SetPriorityClass(hProcess, priorityClass)) {
                                            std::cerr << "Erro ao mudar prioridade! " << GetLastError() << std::endl;
                                        }
                                    }
                                    ImGui::SliderInt("Delay", &g_Globals.General.Delay, 0, 100, "%dms");
                                    ImGui::SliderFloat("Logo Scale", &g_Globals.Visuals.LogoScale, 0.10f, 1.00f, "%.2f");
                                    ImGui::KeyBind("Keybind Menu", &g_Globals.General.MenuKey, 0);
                                }
                                ImGui::EndCustomChild();
                                ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("Bypass Screen", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                    {
                                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.729f, 0.110f, 0.122f, 1.0f));
                                        ImGui::Text("Learn Please:");
                                        ImGui::PopStyleColor();
                                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(200.0f / 255.0f, 200.0f / 255.0f, 200.0f / 255.0f, 1.0f));
                                        ImGui::Text("By clicking on the button you\nunload the panel and\nall the functions\nbut if you want\nyou can inject them again!");
                                        ImGui::PopStyleColor();
                                        if (ImGui::Button("Unload Menu"))
                                        {
                                            g_Globals.General.ShutDown = true;
                                        }
                                    }
                                    ImGui::EndCustomChild();
                                }
                                ImGui::EndGroup();
                            }
                            ImGui::EndGroup();
                        }
                    }
                    else if (CurrentTab == 6)
                    {
                        ImGui::SetCursorPos(ImVec2(20, 35));
                        ImGui::SearchBar("SearchBar", ImVec2(250, 35));
                        ImGui::SetCursorPos(ImVec2(Anima, 85));
                        ImGui::BeginChild("Configs");
                        {
                            ImGui::SetCursorPos(ImVec2(20, 0));
                            ImGui::BeginGroup();
                            {
                                ImGui::CustomChild("Cloud Config", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 330));
                                {
                                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(200.0f / 255.0f, 200.0f / 255.0f, 200.0f / 255.0f, 1.0f));
                                    const char* text = "In Maintenance...";
                                    ImVec2 text_size = ImGui::CalcTextSize(text);
                                    float child_width = ImGui::GetContentRegionAvail().x;
                                    float child_height = ImGui::GetContentRegionAvail().y;
                                    float text_x = (child_width - text_size.x) * 0.5f;
                                    float text_y = (child_height - text_size.y) * 0.5f;
                                    ImGui::SetCursorPos(ImVec2(text_x, text_y));
                                    ImGui::Text("%s", text);
                                    ImGui::PopStyleColor();
                                }
                                ImGui::EndCustomChild();
                                ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                ImGui::BeginGroup();
                                {
                                    ImGui::CustomChild("User Info", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 130));
                                    {
                                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.729f, 0.110f, 0.122f, 1.0f));
                                        ImGui::Text("User Information:");
                                        ImGui::PopStyleColor();
                                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(200.0f / 255.0f, 200.0f / 255.0f, 200.0f / 255.0f, 1.0f));
                                        std::string username = GetUsername();
                                        ImGui::Text("Username: %s", username.c_str());
                                        ImGui::Text("v 1.3.7");
                                        ImGui::Text("Dev: nash (85hz)");
                                        ImGui::PopStyleColor();
                                    }
                                    ImGui::EndCustomChild();
                                }
                                ImGui::EndGroup();
                            }
                            ImGui::EndGroup();
                        }
                    }
                }
                ImGui::EndChild();
                DrawList->AddRect(Pos, Pos + Size, ImGui::GetColorU32(ImGuiCol_Border), ImGui::GetStyle().WindowRounding);
            }
            ImGui::End();
        }
    }

    void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                ResizeWidht = (UINT)LOWORD(lParam);
                ResizeHeight = (UINT)HIWORD(lParam);
            }
            break;
        }

        if (bIsMenuOpen) {
            ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
        }
    }

    void Interface::HandleMenuKey()
    {
        static bool MenuKeyDown = false;
        if (GetAsyncKeyState(g_Globals.General.MenuKey) & 0x8000)
        {
            if (!MenuKeyDown)
            {
                MenuKeyDown = true;
                bIsMenuOpen = !bIsMenuOpen;

                if (bIsMenuOpen) {
                    SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
                    SetForegroundWindow(hWindow);
                }
                else {
                    SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE);
                    SetForegroundWindow(hTargetWindow);
                }
                SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
            }
        }
        else {
            MenuKeyDown = false;
        }
    }

    void Interface::ShutDown() {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        Overlay::ShutDown();
    }
}