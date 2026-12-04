file(GLOB_RECURSE SOURCES "core/*.cpp" "gui/*.cpp" "network/*.cpp")
file(GLOB_RECURSE HEADERS "core/*.hpp" "gui/*.hpp" "network/*.hpp")

list(REMOVE_ITEM SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/gui/main.cpp")

add_library(project_lib ${SOURCES} ${HEADERS})

target_include_directories(project_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/network
)

target_link_libraries(project_lib PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)

add_executable(flashcards gui/main.cpp)
target_include_directories(flashcards PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/gui)
target_link_libraries(flashcards PRIVATE project_lib Qt6::Widgets Qt6::Network)

add_executable(app_server network/server_main.cpp network/server.cpp network/apiclient.cpp)
target_include_directories(app_server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/network)
target_link_libraries(app_server PRIVATE Qt6::Core Qt6::Network)
