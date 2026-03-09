cmake_minimum_required(VERSION 3.10)

# 项目名称和语言（CXX=C++）
project(RayMarching2D VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(FETCHCONTENT_BASE_DIR ${CMAKE_BINARY_DIR}/_deps CACHE PATH "" FORCE)
set(FETCHCONTENT_QUIET FALSE)
include(FetchContent)

# --- 1. GLFW（窗口管理）---
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.9 
    GIT_SHALLOW TRUE  
)

# 配置GLFW：只构建库，不构建示例和测试
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

# --- 2. GLAD（OpenGL加载器）---
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v0.1.36
)
 
# 请求OpenGL 4.3 Core Profile（必须4.3以上才有Compute Shader）
set(GLAD_PROFILE "core" CACHE STRING "" FORCE)
set(GLAD_API "gl=4.3" CACHE STRING "" FORCE)

# --- 3. GLM（数学库）---
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 0.9.9.8
)

FetchContent_MakeAvailable(glfw glad glm)

# 主程序
add_executable(${PROJECT_NAME} 
    src/main.cpp
    src/gl_wrappers/shader.cpp
    src/gl_wrappers/vbo.cpp
    src/gl_wrappers/vao.cpp
    src/gl_wrappers/texture.cpp
)

# 链接
target_link_libraries(${PROJECT_NAME} PRIVATE 
    glfw      
    glad       
    glm::glm  
)

# 复制着色器文件到输出目录（这样exe能找到它们）
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    COMMENT "Copying assets to build directory"
)
