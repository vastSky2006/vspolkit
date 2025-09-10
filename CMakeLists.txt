cmake_minimum_required(VERSION 3.26.0) 
project(VSPolkit VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BUILD_PARALLEL_LEVEL 16)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Svg)
find_package(PkgConfig REQUIRED)
pkg_check_modules(POLKITQT6 REQUIRED polkit-qt6-1)

# 收集源文件
file(GLOB_RECURSE SRC_LIST "src/*.cpp")
file(GLOB_RECURSE INC_LIST "include/*.h")
include_directories("include")

# 设置资源文件
set(PROJECT_RESOURCES
    "res/res.qrc"
)

# 添加可执行文件
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
add_executable(main
    ${SRC_LIST}
    ${INC_LIST}
    ${PROJECT_RESOURCES}
)

# 设置包含目录
target_include_directories(main PRIVATE
    include
    ${POLKITQT6_INCLUDE_DIRS}
)

# 链接库
target_link_libraries(main PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Svg
    ${POLKITQT6_LIBRARIES}
)

# 链接编译命令，可执行程序
execute_process(COMMAND cp -f compile_commands.json ..)

# 测试和打包
include(CTest)
enable_testing()

# 安装规则
install(TARGETS main
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION .
)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
