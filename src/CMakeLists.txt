add_executable(taller
  ${CMAKE_CURRENT_LIST_DIR}/../main.cpp
  ejercicio1_rgb_hsv.cpp
  ejercicio2_saturacion.cpp
  ejercicio3_kmeans.cpp
  ejercicio4_grayworld.cpp
  ejercicio6_gamma.cpp
  ejercicio7_vignette.cpp
)

target_include_directories(taller PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/../include
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(taller PRIVATE ${OpenCV_LIBS})
