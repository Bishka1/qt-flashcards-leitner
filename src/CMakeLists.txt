file(GLOB_RECURSE SOURCES "core/*.cpp" "gui/*.cpp" "network/*.cpp")
file(GLOB_RECURSE HEADERS "core/*.hpp" "gui/*.hpp" "network/*.hpp")

add_library(project_lib ${SOURCES} ${HEADERS})
target_include_directories(project_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(project_lib PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)
