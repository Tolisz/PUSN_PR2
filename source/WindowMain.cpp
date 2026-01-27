#include "WindowMain.hpp"

#include "ValueGuard.hpp"
#include "ChainSolver.hpp"

#include <iostream>

#include <glad/glad.h>
#include <imgui_internal.h>
#include <imgui_impl_glfw.h>

const std::string WindowMain::cs_DockingSpaceName = "DOCKING";
const std::string WindowMain::cs_ViewportWindowName = "Viewport";
const std::string WindowMain::cs_ParametersWindowName = "Parameters";

WindowMain::WindowMain() :
    WindowBase(1792, 1008, "PUSN_PR2")
{
    glfwSwapInterval(1); // Enable vsync for the window
    glfwSetWindowUserPointer(m_window, this);

    glfwSetCursorPosCallback(m_window, &WindowMain::GLFW_CursorPosCallback);
    glfwSetMouseButtonCallback(m_window, &WindowMain::GLFW_MouseButtonCallback);
    glfwSetScrollCallback(m_window, &WindowMain::GLFW_ScrollCallback);

    m_IconsSet.RegisterIcon("chain", "./resources/chain.png");
    m_IconsSet.RegisterIcon("rectangle", "./resources/rectangle.png");
    m_IconsSet.RegisterIcon("animation", "./resources/animation.png");
    m_IconsSet.RegisterIcon("play", "./resources/play.png");
    m_IconsSet.RegisterIcon("pause", "./resources/pause.png");

    m_Context = std::make_shared<Context>();
    m_Scene = std::make_unique<Scene>(m_Context);

    m_Context->parametricSpace.UpdateSpace(m_Context->L1, m_Context->L2, {});
}

void WindowMain::Render(double deltaTime)
{
    glClearColor(0.5f, 0.5f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (m_Context->mode == AppMode::ANIMATION && 
        m_Context->parametricSpace.PathFound() && 
        m_Context->bPlayAnimation)
    {
        float percent = static_cast<float>(deltaTime) / m_Context->animationDuration;
        m_Context->animationPercent += percent;
        m_Context->animationPercent = std::fmod(m_Context->animationPercent, 1.0f);
    }
}

void WindowMain::RenderGUI(double deltaTime)
{
    GUI_Windows();

    static bool show_demo_window = false;
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
}

void WindowMain::GUI_Windows()
{
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    window_flags |= ImGuiWindowFlags_NoTitleBar
        | ImGuiWindowFlags_NoCollapse
        | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoMove
        | ImGuiWindowFlags_NoBringToFrontOnFocus
        | ImGuiWindowFlags_NoNavFocus
        | ImGuiWindowFlags_NoBackground;

    ImGui::Begin(cs_DockingSpaceName.data(), nullptr, window_flags);
    ImGui::PopStyleVar(3);

    ImVec2 dockingRegion = ImGui::GetContentRegionAvail();

    m_DockingSpace = ImGui::GetID(cs_DockingSpaceName.data());
    ImGui::DockSpace(m_DockingSpace, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    auto DefineWindow = [this](const char* name, void (WindowMain::* definition)())
        {
            if (ImGui::Begin(name, nullptr, 0))
            {
                (this->*definition)();
            }
            ImGui::End();
        };

    {
        ValueGuard border(ImGui::GetStyle().WindowBorderSize);
        ValueGuard windowPadding(ImGui::GetStyle().WindowPadding);
        border = 0.0f;
        windowPadding = { 0, 0 };
        
        DefineWindow(cs_ViewportWindowName.c_str(), &WindowMain::GUI_Viewport);
    }

    {
        ValueGuard<float> rounding(ImGui::GetStyle().FrameRounding);
        rounding = 12;
        
        DefineWindow(cs_ParametersWindowName.c_str(), &WindowMain::GUI_Parameters);
    }
    
    if (GetUpdateDocking())
    {
        GUI_UpdateDockingSpace(dockingRegion);
    }

    ImGui::End();
}

void WindowMain::GUI_UpdateDockingSpace(ImVec2 region)
{
    ImGui::DockBuilderAddNode(m_DockingSpace, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(m_DockingSpace, region);

    ImGuiID dock_L, dock_R;
    ImGui::DockBuilderSplitNode(m_DockingSpace, ImGuiDir_Right, 0.3, &dock_R, &dock_L);

    ImGui::DockBuilderDockWindow(cs_ViewportWindowName.data(), dock_L);
    ImGui::DockBuilderDockWindow(cs_ParametersWindowName.data(), dock_R);

    ImGui::DockBuilderFinish(m_DockingSpace);

    SetUpdateDocking(false);
}

void WindowMain::GUI_Viewport()
{
    m_ViewportPosition = ImGui::GetCursorScreenPos();
    b_ViewportHovered = ImGui::IsWindowHovered();

    GUI_UpdateSceneSize();
    m_Scene->Render();
    GUI_ShowRenderedScene();
}

void WindowMain::GUI_UpdateSceneSize()
{
    ImVec2 currentRenderRegion = ImGui::GetContentRegionAvail();

    if (currentRenderRegion.x <= 0 || currentRenderRegion.y <= 0)
    {
        return;
    }

    auto& FrameBuffer = m_Scene->GetFrameBuffer();

    if (currentRenderRegion.x != FrameBuffer.GetWidth() || currentRenderRegion.y != FrameBuffer.GetHeight())
    {
        int width = static_cast<int>(currentRenderRegion.x);
        int height = static_cast<int>(currentRenderRegion.y);

        FrameBuffer.ChangeDimentions(width, height);
    }
}

void WindowMain::GUI_ShowRenderedScene()
{
    GLuint tex = m_Scene->GetFrameBuffer().GetColorTexture();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 currentRenderRegion = ImGui::GetContentRegionAvail();

    ImGui::GetWindowDrawList()->AddImage(
        tex,
        pos,
        ImVec2(pos.x + currentRenderRegion.x, pos.y + currentRenderRegion.y),
        ImVec2(0, 1),
        ImVec2(1, 0)
    );
}

void WindowMain::GUI_Parameters()
{
    ImGui::SeparatorText("Parameter space");

    auto& paramSpace = m_Context->parametricSpace;
    const auto& size = paramSpace.GetSpaceSize();

    ImGui::Image(paramSpace.GetTexture(), ImVec2(size, size));

    ImGui::SeparatorText("Modes");

    auto RemoveCandidateObstacle = [&]()
        {
            m_Context->obstacleCandidate = std::nullopt;
        };

    auto ResetChainPath = [&]() 
        {
            if (m_Context->mode != AppMode::ANIMATION)
            {
                return;
            }

            m_Context->bPlayAnimation = false;
            m_Context->animationPercent = 0.0f;
            m_Context->parametricSpace.UpdateSpace(m_Context->L1, m_Context->L2, m_Context->obstacles);
        };

    bool bIsCurrentMode = m_Context->mode == AppMode::EDIT_START_END_CHAINS;
    ImVec4 tintColor = bIsCurrentMode ? ImVec4(0, 1, 0, 1) : ImVec4(0, 0, 0, 1);
     
    ImGui::BeginDisabled(bIsCurrentMode);
    if (ImGui::ImageButton("##Chain", m_IconsSet.GetIconTexture("chain"), {40, 40}, {0, 0}, {1, 1}, {0, 0, 0, 0}, tintColor))
    {
        ResetChainPath();
        m_Context->mode = AppMode::EDIT_START_END_CHAINS;
        RemoveCandidateObstacle();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();

    bIsCurrentMode = m_Context->mode == AppMode::EDIT_OBSTACLES;
    tintColor = bIsCurrentMode ? ImVec4(0, 1, 0, 1) : ImVec4(0, 0, 0, 1);
    
    ImGui::BeginDisabled(bIsCurrentMode);
    if (ImGui::ImageButton("##Rectangle", m_IconsSet.GetIconTexture("rectangle"), {40, 40}, {0, 0}, {1, 1}, {0, 0, 0, 0}, tintColor))
    {
        ResetChainPath();
        m_Context->mode = AppMode::EDIT_OBSTACLES;
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    
    bIsCurrentMode = m_Context->mode == AppMode::ANIMATION;
    tintColor = bIsCurrentMode ? ImVec4(0, 1, 0, 1) : ImVec4(0, 0, 0, 1);
    bool bStartEndChainsDefined = m_Context->chainConfiguration_start.has_value() && m_Context->chainConfiguration_end.has_value();
    
    ImGui::BeginDisabled(!bStartEndChainsDefined || bIsCurrentMode);
    if (ImGui::ImageButton("##Animation", m_IconsSet.GetIconTexture("animation"), {40, 40}, {0, 0}, {1, 1}, {0, 0, 0, 0}, tintColor))
    {
        m_Context->mode = AppMode::ANIMATION;
        RemoveCandidateObstacle();
        m_Context->parametricSpace.FindPath(m_Context->chainConfiguration_start.value(), m_Context->chainConfiguration_end.value());
    }
    ImGui::EndDisabled();

    ImGui::SeparatorText("Configuration");

    bool DisableChainsConfiguration = m_Context->mode != AppMode::EDIT_START_END_CHAINS; 
    ImGui::BeginDisabled(DisableChainsConfiguration);

    bool bChangedLength = false;
    bChangedLength |= ImGui::DragFloat("L1", &m_Context->L1, 0.1f, 0.1f, std::numeric_limits<float>::max(), "%.3f", ImGuiSliderFlags_AlwaysClamp);
    bChangedLength |= ImGui::DragFloat("L2", &m_Context->L2, 0.1f, 0.1f, std::numeric_limits<float>::max(), "%.3f", ImGuiSliderFlags_AlwaysClamp);

    ImGui::EndDisabled();

    if (bChangedLength)
    {
        // Just remove alread defined chains
        m_Context->chainConfiguration_start = std::nullopt;
        m_Context->chainConfiguration_end = std::nullopt;

        m_Context->parametricSpace.UpdateSpace(m_Context->L1, m_Context->L2, m_Context->obstacles);
    }

    ImGui::SeparatorText("Animation");

    ImGui::BeginDisabled(m_Context->mode != AppMode::ANIMATION || !m_Context->parametricSpace.PathFound());

    if (ImGui::ImageButton("##PlayPause", m_IconsSet.GetIconTexture(m_Context->bPlayAnimation ? "pause" : "play"), {40, 40}, {0, 0}, {1, 1}, {0, 0, 0, 0}, ImVec4(0, 0, 0, 1)))
    {
        m_Context->bPlayAnimation = !m_Context->bPlayAnimation;
    }

    ImGui::SameLine();

    ImGui::BeginGroup();
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.6f);
    ImGui::DragFloat("Animation Duration", &m_Context->animationDuration, 0.05f, 0.01f, 100.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.6f);
    ImGui::BeginDisabled(m_Context->bPlayAnimation);
    ImGui::SliderFloat("Animation Percent", &m_Context->animationPercent, 0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::EndDisabled();
    ImGui::EndGroup();

    ImGui::EndDisabled();
}

bool WindowMain::GetUpdateDocking()
{
    return b_UpdateDocking;
}

void WindowMain::SetUpdateDocking(bool updateDocking)
{
    b_UpdateDocking = updateDocking;
}

/* static */
WindowMain& WindowMain::GetWindow(GLFWwindow* window)
{
	WindowMain* myWindow = reinterpret_cast<WindowMain*>(glfwGetWindowUserPointer(window));
	return *myWindow;
}


/* static */ 
void WindowMain::GLFW_CursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);

    WindowMain& w = GetWindow(window);
    if (!w.b_ViewportHovered)
    {
        return;
    }

    float x = static_cast<float>(xpos);
    float y = static_cast<float>(ypos);

    glm::vec2 relativeMousePos = { x - w.m_ViewportPosition.x, y - w.m_ViewportPosition.y};
    glm::vec2 scenePos = w.m_Scene->Convert_WindowToWorld(relativeMousePos);

    auto HandleChainsMode = [&]()
        {
            const auto& L1 = w.m_Context->L1;
            const auto& L2 = w.m_Context->L2;

            auto chains = ChainSolver::Inverse(L1, L2, scenePos);

            if (chains.has_value())
            {
                w.m_Context->chainCandidates.first = chains.value().first;
                w.m_Context->chainCandidates.second = chains.value().second;

                auto IntersectWithObstacles = [&](chain_opt& chain) 
                    {
                        for (const auto& obstacle : w.m_Context->obstacles)
                        {
                            if (ChainSolver::ObstacleIntersection(L1, L2, chain.value(), obstacle))
                            {
                                chain = std::nullopt;
                                return;
                            }
                        }
                    };
                
                // std::cout << "CHAIN 1: " << glm::degrees(chains.value().first.a1) << ", " << glm::degrees(chains.value().first.a2) << std::endl;
                // std::cout << "CHAIN 2: " << glm::degrees(chains.value().second.a1) << ", " << glm::degrees(chains.value().second.a2) << std::endl << std::endl;

                IntersectWithObstacles(w.m_Context->chainCandidates.first);
                IntersectWithObstacles(w.m_Context->chainCandidates.second);
            }
            else 
            {
                w.m_Context->chainCandidates.first = std::nullopt;
                w.m_Context->chainCandidates.second = std::nullopt;
            }            
        };

    auto HandleRectanglesMode = [&]() 
        {
            if (w.m_Context->obstacleCandidate.has_value())
            {
                w.m_Context->obstacleCandidate.value().end = scenePos;
                return;
            }
            else if (w.m_Context->obstacleToChange.has_value())
            {
                w.SetCornerPostion(relativeMousePos);
            }
        };

    if (w.m_Context->mode == AppMode::EDIT_START_END_CHAINS)
    {
        HandleChainsMode();
    }
    else if (w.m_Context->mode == AppMode::EDIT_OBSTACLES)
    {
        HandleRectanglesMode();
    }
}

/* static */ 
void WindowMain::GLFW_MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);

    WindowMain& w = GetWindow(window);
    if (!w.b_ViewportHovered)
    {
        return;
    }
    
    auto HandleChainsMode = [&]()
        {
            // Handle only when button is pressed
            if (action != GLFW_PRESS)
            {
                return;
            }
            
            if (button == GLFW_MOUSE_BUTTON_LEFT)
            {
                // Change solution to be accepted
                w.m_Context->bChainSolutionFirst = !w.m_Context->bChainSolutionFirst;
            }
            else if (button == GLFW_MOUSE_BUTTON_RIGHT)
            {
                // Try to accept solution
                auto AcceptSolution = [&w](const chain_opt& chainToSet)
                    { 
                        if (w.m_Context->bSetStartChain)
                        {
                            w.m_Context->chainConfiguration_start = chainToSet;
                            w.m_Context->bSetStartChain = false;
                        }
                        else 
                        {
                            w.m_Context->chainConfiguration_end = chainToSet;
                            w.m_Context->bSetStartChain = true;                            
                        }                        
                    };

                if (w.m_Context->bChainSolutionFirst)
                {
                    chain_opt chainToSet;
                    if (w.m_Context->chainCandidates.first.has_value())
                    {
                        chainToSet = w.m_Context->chainCandidates.first;
                    }
                    else if (w.m_Context->chainCandidates.second.has_value())
                    {
                        chainToSet = w.m_Context->chainCandidates.second;
                    }

                    AcceptSolution(chainToSet);                 
                }
                else 
                {
                    chain_opt chainToSet;
                    if (w.m_Context->chainCandidates.second.has_value())
                    {
                        chainToSet = w.m_Context->chainCandidates.second;
                    }
                    else if (w.m_Context->chainCandidates.first.has_value())
                    {
                        chainToSet = w.m_Context->chainCandidates.first;
                    }

                    AcceptSolution(chainToSet);                 
                }
            }
            else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
            {
                if (w.m_Context->chainConfiguration_start.has_value() && w.m_Context->chainConfiguration_end)
                {
                    w.m_Context->bSetStartChain = !w.m_Context->bSetStartChain;
                }
            }
        };

    auto HandleRectanglesMode = [&]() 
        {
            // Handle only when button is pressed
            if (action != GLFW_PRESS)
            {
                return;
            }

            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);

            float x = static_cast<float>(xpos),
                  y = static_cast<float>(ypos);

            glm::vec2 relativeMousePos = { x - w.m_ViewportPosition.x, y - w.m_ViewportPosition.y};
            glm::vec2 scenePos = w.m_Scene->Convert_WindowToWorld(relativeMousePos);

            const auto& L1 = w.m_Context->L1;
            const auto& L2 = w.m_Context->L2;
            
            // MODIFY OBSTACLE LOGIC
            if (mods == GLFW_MOD_CONTROL)
            {
                if (button == GLFW_MOUSE_BUTTON_LEFT)
                {
                    if (!w.m_Context->obstacleToChange.has_value())
                    {
                        for (auto it = w.m_Context->obstacles.begin(); it != w.m_Context->obstacles.end(); ++it)
                        {
                            const auto& r1 = it->start;
                            const auto& r3 = it->end;
                            const glm::vec2 r2 = {r3.x, r1.y};
                            const glm::vec2 r4 = {r1.x, r3.y};
                            
                            glm::vec2 corners[4] = { 
                                w.m_Scene->Convert_WorldToWindow(r1),
                                w.m_Scene->Convert_WorldToWindow(r2),
                                w.m_Scene->Convert_WorldToWindow(r3),
                                w.m_Scene->Convert_WorldToWindow(r4) 
                            };

                            const float minimalPixelDistance = 10.0f;
                            bool bFoundCorner = false;
                            for (int i = 0; i < 4; ++i)
                            {
                                if (glm::distance(relativeMousePos, corners[i]) < minimalPixelDistance) 
                                {
                                    w.m_Context->obstacleToChange = it;
                                    w.m_Context->obstacleCorner = i;
                                    bFoundCorner = true;
                                    break;
                                }
                            }

                            if (bFoundCorner)
                            {
                                w.SetCornerPostion(relativeMousePos);
                                break;
                            }
                        }
                    }
                    else 
                    {
                        w.CheckDefinedChainsToRemove(*w.m_Context->obstacleToChange.value());

                        w.m_Context->obstacleToChange = std::nullopt;
                        w.m_Context->obstacleCorner = std::nullopt;
                        w.m_Context->parametricSpace.UpdateSpace(L1, L2, w.m_Context->obstacles);
                    }
                }

                return;
            }

            if (w.m_Context->obstacleToChange.has_value())
            {
                return;
            }

            // ADD / REMOVE OBSTACLES LOGIC
            if (button == GLFW_MOUSE_BUTTON_LEFT)
            {
                if (!w.m_Context->obstacleCandidate.has_value())
                {
                    // Create a new candidate
                    RectangleObstacle obstacle;
                    obstacle.start = scenePos;
                    obstacle.end = scenePos;

                    w.m_Context->obstacleCandidate = obstacle; 
                }
                else 
                {
                    // Accept the candidate
                    auto& candidate = w.m_Context->obstacleCandidate;
                    w.m_Context->obstacles.push_back(candidate.value());
                    
                    w.CheckDefinedChainsToRemove(candidate.value());
                    candidate = std::nullopt;

                    // Update parametric space
                    w.m_Context->parametricSpace.UpdateSpace(L1, L2, w.m_Context->obstacles);
                }
            }
            else if (button == GLFW_MOUSE_BUTTON_RIGHT)
            {
                // Delete obstacle (if visible)
                
                if (w.m_Context->obstacleCandidate.has_value())
                {
                    return;
                }
                
			    auto IsInside = [&](const RectangleObstacle& rect) 
				{
                    const auto& r1 = rect.start;
                    const auto& r3 = rect.end;
                    const auto& p = scenePos;

					return 	p.x >= std::min(r1.x, r3.x) && p.x <= std::max(r1.x, r3.x) &&
							p.y >= std::min(r1.y, r3.y) && p.y <= std::max(r1.y, r3.y);
				};

                auto it = std::find_if(w.m_Context->obstacles.begin(), w.m_Context->obstacles.end(), IsInside);
                w.m_Context->obstacles.erase(it);
                w.m_Context->parametricSpace.UpdateSpace(L1, L2, w.m_Context->obstacles);
            }
        };

    if (w.m_Context->mode == AppMode::EDIT_START_END_CHAINS)
    {
        HandleChainsMode();
    }
    else if (w.m_Context->mode == AppMode::EDIT_OBSTACLES)
    {
        HandleRectanglesMode();
    }
}

/* static */  
void WindowMain::GLFW_ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    ImGui_ImplGlfw_ScrollCallback(window, xoffset, yoffset);

    WindowMain& w = GetWindow(window);
    if (!w.b_ViewportHovered)
    {
        return;
    }

    float currentScaler = w.m_Scene->GetScaler();
    w.m_Scene->SetScaler(currentScaler - 0.5f * static_cast<float>(yoffset));
}

void WindowMain::SetCornerPostion(const glm::vec2& screenPos)
{
    if (!m_Context->obstacleToChange.has_value())
    {
        return;
    }

    auto obstacle = m_Context->obstacleToChange.value();
    int corner = m_Context->obstacleCorner.value();

    glm::vec2 worldPos = m_Scene->Convert_WindowToWorld(screenPos);

    if (corner == 0)
    {
        obstacle->start = worldPos;
    }
    else if (corner == 1)
    {
        obstacle->start.y = worldPos.y;
        obstacle->end.x = worldPos.x;
    }
    else if (corner == 2)
    {
        obstacle->end = worldPos;
    }
    else if (corner == 3)
    {
        obstacle->end.y = worldPos.y;
        obstacle->start.x = worldPos.x;
    }
}

void WindowMain::CheckDefinedChainsToRemove(const RectangleObstacle& obstacle)
{
    const auto& L1 = m_Context->L1;
    const auto& L2 = m_Context->L2;

    // Check if set chains should be redefined
    bool bRemovedStart = false;
    bool bRemovedEnd = false;
    if (m_Context->chainConfiguration_start.has_value())
    {
        if (ChainSolver::ObstacleIntersection(L1, L2, m_Context->chainConfiguration_start.value(), obstacle))
        {
            m_Context->chainConfiguration_start = std::nullopt;
            bRemovedStart = true;
        }
    }

    if (m_Context->chainConfiguration_end.has_value())
    {
        if (ChainSolver::ObstacleIntersection(L1, L2, m_Context->chainConfiguration_end.value(), obstacle))
        {
            m_Context->chainConfiguration_end = std::nullopt;
            bRemovedEnd = true;
        }
    }   

    // Update chain mode
    if ((bRemovedStart && bRemovedEnd) || (bRemovedStart && !bRemovedEnd))
    {
        m_Context->bSetStartChain = true;
    }
    else if (!bRemovedStart && bRemovedEnd)
    {
        m_Context->bSetStartChain = false;
    }
}