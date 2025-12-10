# src/minirt/CMakeLists.txt
set(MINIRT_SOURCES
    camera.cpp
    image.cpp
    color.cpp
    jpge.cpp
    material.cpp
    point_light.cpp
    point_3d.cpp
    ray.cpp
    sampler.cpp
    scene.cpp
    scene_loader.cpp
    sphere.cpp
    vector_3d.cpp
    view_plane.cpp
)

add_library(minirt STATIC ${MINIRT_SOURCES})

# ВАЖНО: добавляем include папку на уровень выше (src),
# чтобы #include "minirt/minirt.h" работал в тестах.
target_include_directories(minirt PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_compile_features(minirt PUBLIC cxx_std_17)

install(TARGETS minirt DESTINATION lib)
install(DIRECTORY . DESTINATION include/minirt FILES_MATCHING PATTERN "*.h")
