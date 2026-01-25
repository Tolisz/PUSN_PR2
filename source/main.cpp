#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "WindowMain.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

bool InitGLFW();

int main()
{
    if (!InitGLFW())
    {
        return 1;
    }

    IMGUI_CHECKVERSION();

    {
        std::unique_ptr<WindowBase> window = std::make_unique<WindowMain>();
        window->MakeCurrent();
        window->RunLoop();
    }

    glfwTerminate();
    return 0;
}

bool InitGLFW()
{
    glfwSetErrorCallback([](int error_code, const char* description)
        {
            std::cout << "GLFW error " << error_code << ": " << description << std::endl;
        });

    if (!glfwInit())
    {
        return false;
    }

    return true;
}