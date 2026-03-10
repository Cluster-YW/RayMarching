# ==========================================
# 1. 基础设置
# ==========================================
cmake_minimum_required(VERSION 3.16)  # 提升版本以支持PRECOMPILE_HEADERS等现代特性
project(RayMarching2D 
    VERSION 1.0 
    DESCRIPTION "Real-time 2D SDF Renderer with JFA"
    LANGUAGES CXX
)

# C++标准设置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # 严格标准，不用GNU扩展

# 构建输出目录（所有可执行文件/库放这里，不污染源码树）
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ==========================================
# 2. 依赖管理（FetchContent）
# ==========================================
include(FetchContent)

# 设置FetchContent下载目录（避免出现在项目根目录）
set(FETCHCONTENT_BASE_DIR ${CMAKE_BINARY_DIR}/_deps)
set(FETCHCONTENT_QUIET FALSE)  # 显示下载进度

# --- GLFW（窗口系统）---
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.9
    GIT_SHALLOW TRUE  # 只下载最新commit，节省时间和空间
)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

# --- GLAD（OpenGL加载器）---
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v0.1.36
)
set(GLAD_PROFILE "core" CACHE STRING "" FORCE)
set(GLAD_API "gl=4.3" CACHE STRING "" FORCE)

# --- GLM（数学库）---
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 0.9.9.8
)

# 实际下载并构建（惰性求值，只在需要时执行）
FetchContent_MakeAvailable(glfw glad glm)

# ==========================================
# 3. 核心可执行文件定义
# ==========================================
add_executable(${PROJECT_NAME})

# --- 3.1 源文件组织（使用target_sources，现代CMake推荐）---
# PRIVATE表示这些源文件只用于此目标，不传播给依赖者
target_sources(${PROJECT_NAME} PRIVATE
    # 入口
    src/main.cpp
    
    # 应用程序架构
    src/application.cpp
    src/application.h
    
    # SDF生成器（策略模式实现）
    src/generators/sdf_generator.h              # 接口（头文件也要列，清晰）
    src/generators/brute_force_generator.cpp
    src/generators/brute_force_generator.h
    src/generators/jfa_generator.cpp          
    src/generators/jfa_generator.h

    # 渲染器（策略模式实现）
    src/renderers/renderer.h                   # 接口
    src/renderers/texture_renderer.cpp
    src/renderers/texture_renderer.h
    src/renderers/debug_raymarch_renderer.cpp 
    src/renderers/debug_raymarch_renderer.h
    
    # OpenGL包装类（RAII封装）
    src/gl_wrappers/shader.cpp
    src/gl_wrappers/shader.h
    src/gl_wrappers/texture.cpp
    src/gl_wrappers/texture.h
    src/gl_wrappers/vao.cpp
    src/gl_wrappers/vao.h
    src/gl_wrappers/vbo.cpp
    src/gl_wrappers/vbo.h
)

# --- 3.2 头文件包含路径 ---
# PUBLIC：使用此库的目标也能看到这些路径（这里executable就是最终目标）
# ${CMAKE_CURRENT_SOURCE_DIR} = 项目根目录（CMakeLists.txt所在目录）
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src           # 允许 #include "application.h"
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl_wrappers
    ${CMAKE_CURRENT_SOURCE_DIR}/src/generators
)

# --- 3.3 链接库 ---
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw        # 窗口和输入
    glad        # OpenGL函数指针
    glm::glm    # GLM的CMake目标（现代用法）
)

# ==========================================
# 4. 编译选项与优化
# ==========================================
# 区分编译配置（Debug vs Release）
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # Debug模式：启用断言、调试符号，关闭优化
    target_compile_definitions(${PROJECT_NAME} PRIVATE 
        DEBUG 
        _DEBUG 
        GL_DEBUG  # 我们自己的调试宏
    )
    target_compile_options(${PROJECT_NAME} PRIVATE
        -g                  # GCC/Clang调试符号
        -O0                 # 关闭优化（便于调试）
        -Wall -Wextra       # 开启所有警告
        -Wpedantic          # 严格标准检查
    )
else()
    # Release模式：启用优化，去除调试符号
    target_compile_definitions(${PROJECT_NAME} PRIVATE 
        NDEBUG 
        RELEASE
    )
    target_compile_options(${PROJECT_NAME} PRIVATE
        -O3                 # 最高优化
        -march=native       # 针对当前CPU架构优化（如AVX指令集）
        -flto               # 链接时优化（Link Time Optimization）
    )
endif()

# MSVC特定选项（如果你之后切换到Visual Studio）
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX-)  # 警告等级4，但不当错误
    # 设置启动项目（Visual Studio解决方案里高亮显示）
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY 
        VS_STARTUP_PROJECT ${PROJECT_NAME}
    )
endif()

# ==========================================
# 5. 资源文件处理（自动复制）
# ==========================================
# 自定义命令：每次构建后自动复制assets到输出目录
# POST_BUILD：链接完成后执行

# 获取所有资源文件（排除版本控制文件）
file(GLOB_RECURSE ASSET_FILES 
    LIST_DIRECTORIES false
    CONFIGURE_DEPENDS  # CMake 3.12+：自动检测新文件
    "${CMAKE_SOURCE_DIR}/assets/*"
)

# 方案2：独立复制目标（解决POST_BUILD不触发问题）
add_custom_target(sync_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_SOURCE_DIR}/assets
        ${TARGET_DIR}/assets
    DEPENDS ${ASSET_FILES}
    COMMENT "Synchronizing assets..."
)

add_dependencies(${PROJECT_NAME} sync_assets)

# 保留POST_BUILD作为备份（首次构建确保存在）
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_SOURCE_DIR}/assets
        ${TARGET_DIR}/assets
    COMMENT "Backup asset sync..."
)

# 创建清理目标（make clean-assets）
add_custom_target(clean-assets
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${TARGET_DIR}/assets
    COMMENT "Cleaning copied assets..."
)

# ==========================================
# 6. 安装与打包（可选，为后续发布准备）
# ==========================================
# 安装目标（make install时执行）
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin          # 可执行文件
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# 安装资源（保留目录结构）
install(DIRECTORY assets/ 
    DESTINATION share/${PROJECT_NAME}/assets
)

# ==========================================
# 7. 开发者便利功能
# ==========================================
# 创建一个"run"目标，可以直接"cmake --build . --target run"运行
add_custom_target(run
    COMMAND ${PROJECT_NAME}
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    COMMENT "Running ${PROJECT_NAME}..."
)

# 启用CTest（后续可以添加单元测试）
enable_testing()
# add_test(NAME SDFTest COMMAND ${PROJECT_NAME} --test)  # 示例