add_executable (ChaseCamera "main.cpp" "ChaseCamera.cpp" "Ship.cpp" "ChaseCameraGame.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ChaseCamera PROPERTY CXX_STANDARD 20)
endif()


# TODO: Add tests and install targets if needed.
find_package(xnpp CONFIG REQUIRED)
target_link_libraries(ChaseCamera PRIVATE xnpp::xnpp)

xnpp_build_content(ChaseCamera)