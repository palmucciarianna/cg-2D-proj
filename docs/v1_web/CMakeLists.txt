cmake_minimum_required(VERSION 3.16)
project(Interactive2DWorldV1 VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXECUTABLE_SUFFIX ".html")

set(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(CONSEGNA_DIR "${ROOT_DIR}/consegna")
set(PROJ2D_DIR "${ROOT_DIR}/proj-2D")

add_library(imgui STATIC
    ${PROJ2D_DIR}/external/imgui/imgui.cpp
    ${PROJ2D_DIR}/external/imgui/imgui_draw.cpp
    ${PROJ2D_DIR}/external/imgui/imgui_tables.cpp
    ${PROJ2D_DIR}/external/imgui/imgui_widgets.cpp
    ${PROJ2D_DIR}/external/imgui/backends/imgui_impl_glfw.cpp
    ${PROJ2D_DIR}/external/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    ${PROJ2D_DIR}/external/imgui
    ${PROJ2D_DIR}/external/imgui/backends
)
target_compile_options(imgui PUBLIC -s USE_GLFW=3)

file(GLOB CONSEGNA_SRCS "${CONSEGNA_DIR}/src/*.cpp")
list(REMOVE_ITEM CONSEGNA_SRCS
    "${CONSEGNA_DIR}/src/main.cpp"
    "${CONSEGNA_DIR}/src/ShaderMaker.cpp"
)

add_executable(Interactive2DWorldV1
    ${CONSEGNA_SRCS}
    "${CMAKE_CURRENT_SOURCE_DIR}/main_v1_web.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ShaderMaker_v1_web.cpp"
)

target_include_directories(Interactive2DWorldV1 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CONSEGNA_DIR}/include"
    "${PROJ2D_DIR}/external"
    "${PROJ2D_DIR}/external/glm"
    "${PROJ2D_DIR}/external/imgui"
    "${PROJ2D_DIR}/external/imgui/backends"
)

target_link_libraries(Interactive2DWorldV1 PRIVATE imgui)
target_compile_options(Interactive2DWorldV1 PRIVATE -s USE_GLFW=3)
target_link_options(Interactive2DWorldV1 PRIVATE
    -s USE_GLFW=3
    -s USE_WEBGL2=1
    -s FULL_ES3=1
    -s WASM=1
    -s ALLOW_MEMORY_GROWTH=1
    -s NO_EXIT_RUNTIME=1
    --preload-file ${PROJ2D_DIR}/assets@/assets
    --shell-file ${PROJ2D_DIR}/web/shell_minimal.html
)
