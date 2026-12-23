add_executable (BillboardProject "Game1.cpp" )

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET BillboardProject PROPERTY CXX_STANDARD 20)
endif()

find_package(xnpp CONFIG REQUIRED)
target_link_libraries(BillboardProject PRIVATE xnpp::xnpp)

add_executable(billboard-content-cli
    ContentPipeline/main.cpp
 "ContentPipeline/VegetationProcessor.cpp")
target_link_libraries(billboard-content-cli PRIVATE xnpp::xnpp xnpp::xnpp-content-pipeline)

xnpp_build_content(BillboardProject "" "" billboard-content-cli)