message(STATUS "building middlewares...")

add_subdirectory(led_control)
add_subdirectory(temperature)


add_library(middleware INTERFACE)

target_link_libraries(middleware INTERFACE
  driver
  led_control
  temperature
)

message(STATUS "building middlewares completed!")
