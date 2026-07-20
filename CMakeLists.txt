cmake_minimum_required(VERSION 3.10)
project(ConsoleTextEditor)

set(CMAKE_CXX_STANDARD 17)

# Знайти бібліотеку ncurses
find_package(Curses REQUIRED)

# Додати виконуваний файл
add_executable(ConsoleTextEditor src/main.cpp src/editor.cpp
)

# Підключити ncurses
target_link_libraries(ConsoleTextEditor ${CURSES_LIBRARIES})

# Додати заголовки ncurses
target_include_directories(ConsoleTextEditor PRIVATE ${CURSES_INCLUDE_DIRS})