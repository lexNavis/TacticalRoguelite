# CMakeList.txt: проект CMake для TacticalRoguelite; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
cmake_minimum_required(VERSION 3.28)
project ("TacticalRoguelite")

# Добавьте источник в исполняемый файл этого проекта.
add_executable (TacticalRoguelite "src/main.cpp"  "src/core/Game.hpp" "src/core/Game.cpp" "src/ui/UIScreen.cpp"  "src/ui/components/Button.cpp" "src/utils/PathUtils.cpp" "src/ui/components/UIComponent.cpp" "src/factories/UIComponentFactory.cpp" "src/factories/UIWindowFactory.cpp" "src/ui/loaders/UIConfigLoader.cpp" "src/ui/windows/UIWindow.cpp" "src/ui/components/RotaryKnob.cpp" "src/ui/components/Widget.cpp")

# Добавим папки с заголовками
target_include_directories(TacticalRoguelite
	PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
)


set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

target_compile_features(TacticalRoguelite PRIVATE cxx_std_20)
target_compile_options(TacticalRoguelite PRIVATE /utf-8)
target_link_libraries(TacticalRoguelite PRIVATE 
    SFML::Graphics
    nlohmann_json::nlohmann_json
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT TacticalRoguelite)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

find_package(Doxygen)

if(Doxygen_FOUND)
    set(DOXYGEN_CONFIG "${PROJECT_SOURCE_DIR}/Doxyfile")

    doxygen_add_docs(
        docs
        ${PROJECT_SOURCE_DIR}/src
        CONFIG_FILE ${DOXYGEN_CONFIG}
    )
endif()
