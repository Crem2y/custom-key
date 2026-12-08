message(STATUS "building drivers...")

add_subdirectory(led_builtin)
add_subdirectory(system_time)
add_subdirectory(temp_builtin)
add_subdirectory(btn_matrix)
add_subdirectory(usb_device)


add_library(driver INTERFACE)

target_link_libraries(driver INTERFACE
  lib
  led_builtin
  system_time
  temp_builtin
  btn_matrix
  usb_device
)

message(STATUS "building drivers completed!")
