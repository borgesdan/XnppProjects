cmake_minimum_required (VERSION 3.12)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("XnppProjects")

option(BUILD_BLANK "Build blank project" ON)
option(BUILD_PLATFORMER "Build platformer project" ON)
option(BUILD_AIMING "Build aiming project" ON)
option(BUILD_BILLBOARD "Build billboard project" ON)
option(BUILD_CHASECAMERA "Build chase camera project" ON)

if (BUILD_BLANK)
	add_subdirectory("01_blank_project")
endif()

if (BUILD_PLATFORMER)
	add_subdirectory("02_platformer")
endif()

if (BUILD_AIMING)
	add_subdirectory("03_aiming")
endif()

if (BUILD_BILLBOARD)
	add_subdirectory("04_billboard")
endif()

if (BUILD_CHASECAMERA)
	add_subdirectory("05_chase_camera")
endif()