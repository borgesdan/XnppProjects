add_executable (AimingProject "Game1.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET AimingProject PROPERTY CXX_STANDARD 20)
endif()


# TODO: Add tests and install targets if needed.
find_package(xnpp CONFIG REQUIRED)
target_link_libraries(AimingProject PRIVATE xnpp::xnpp)

xnpp_build_content(AimingProject)