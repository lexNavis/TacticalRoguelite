# CMakeList.txt: проект CMake для TacticalRoguelite; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
cmake_minimum_required (VERSION 3.8)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("TacticalRoguelite")

# Добавьте источник в исполняемый файл этого проекта.
add_executable (TacticalRoguelite "src/main.cpp"  "src/core/Game.hpp" "src/core/Game.cpp")

# Добавим папки с заголовками
target_include_directories(TacticalRoguelite
	PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
