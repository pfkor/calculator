# Минимальная версия CMake
cmake_minimum_required(VERSION 3.10)

# Название проекта и версия
project(ExpressionCalculator VERSION 1.0.0)

# Устанавливаем стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включаем предупреждения
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(/W4 /WX)
endif()

# Выбираем тип сборки по умолчанию
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING
        "Тип сборки: Debug, Release, RelWithDebInfo, MinSizeRel" FORCE)
endif()

# --- Настройка путей ---
# Получаем абсолютный путь к корню проекта
set(PROJECT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

# Создаём интерфейсную библиотеку для include-директорий
add_library(ExpressionCalculator_include INTERFACE)
target_include_directories(ExpressionCalculator_include INTERFACE 
    ${PROJECT_ROOT}/include
)

# --- Исходные файлы ---
# Явно указываем пути к исходным файлам
set(SOURCES
    ${PROJECT_ROOT}/src/main.cpp
    ${PROJECT_ROOT}/src/lexer.cpp
    ${PROJECT_ROOT}/src/parser.cpp
    ${PROJECT_ROOT}/src/ast.cpp
    ${PROJECT_ROOT}/src/context.cpp
)

set(LIBRARY_SOURCES
    ${PROJECT_ROOT}/src/lexer.cpp
    ${PROJECT_ROOT}/src/parser.cpp
    ${PROJECT_ROOT}/src/ast.cpp
    ${PROJECT_ROOT}/src/context.cpp
)

# Проверяем, существуют ли файлы (для отладки)
foreach(SOURCE_FILE ${SOURCES})
    if(NOT EXISTS ${SOURCE_FILE})
        message(WARNING "Файл не найден: ${SOURCE_FILE}")
    endif()
endforeach()

# --- Исполняемый файл ---
add_executable(calculator ${SOURCES})

# Подключаем заголовочные файлы
target_link_libraries(calculator
    ExpressionCalculator_include
)

# --- Статическая библиотека ---
add_library(ExpressionCalculator_static STATIC ${LIBRARY_SOURCES})

target_link_libraries(ExpressionCalculator_static
    ExpressionCalculator_include
)

# --- Динамическая библиотека ---
add_library(ExpressionCalculator_shared SHARED ${LIBRARY_SOURCES})

target_link_libraries(ExpressionCalculator_shared
    ExpressionCalculator_include
)

# Устанавливаем свойства для библиотек
set_target_properties(ExpressionCalculator_shared PROPERTIES
    OUTPUT_NAME ExpressionCalculator
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)

# --- Вывод информации ---
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Source directory: ${PROJECT_ROOT}/src")
message(STATUS "Include directory: ${PROJECT_ROOT}/include")