cmake_minimum_required(VERSION 3.10)
project(plugin_demo)

set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_SOURCE_DIR}/include) #CMAKE_SOURCE_DIR指的是根目录的CMakeLists

# 主程序
add_executable(plugin_demo main.cpp)
target_link_libraries(plugin_demo dl)  # 链接dl库

# 包含插件目录
add_subdirectory(plugins/add_plugin)
add_subdirectory(plugins/multiply_plugin)




# 新建目录,用于输出插件
# file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/plugins/add_plugin)
# file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/plugins/multiply_plugin)