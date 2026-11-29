#define GLFW_INCLUDE_NONE
#include <GLES3/gl3.h>
#include <GLFW/glfw3.h>
#include <emscripten.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "GameWorld.h"
#include "Input.h"
#include <iostream>

const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

struct MainLoopContext
{
    GLFWwindow* window;
    GameWorld* gameWorld;
    float lastTime;
};

static void emscriptenMainLoop(void* arg)
{
    MainLoopContext* ctx = static_cast<MainLoopContext*>(arg);

    float currentTime = static_cast<float>(glfwGetTime());
    float deltaTime = currentTime - ctx->lastTime;
    ctx->lastTime = currentTime;
    if (deltaTime > 0.05f) deltaTime = 0.05f;

    glfwPollEvents();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ctx->gameWorld->update(deltaTime, ctx->window);

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(ctx->window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    ctx->gameWorld->render(currentTime);
    ctx->gameWorld->renderUI(deltaTime);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(ctx->window);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "[ERRORE] Inizializzazione GLFW fallita!\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Astro-Miner 2D v1", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, Input::keyCallback);
    glfwSetCursorPosCallback(window, Input::cursorPositionCallback);
    glfwSetFramebufferSizeCallback(window, Input::framebufferSizeCallback);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.IniFilename = nullptr;
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 300 es");

    static GameWorld gameWorld(SCR_WIDTH, SCR_HEIGHT);
    gameWorld.init("assets");

    static MainLoopContext ctx{ window, &gameWorld, static_cast<float>(glfwGetTime()) };
    emscripten_set_main_loop_arg(emscriptenMainLoop, &ctx, 0, true);
    return 0;
}
