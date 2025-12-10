cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(thermal_controller)

target_sources(app PRIVATE
  src/main.c
  src/hardware.c
  src/rtdb.c
  src/adc_task.c
  src/control_task.c
  src/actuator_task.c
  src/ui_task.c
  src/leds_task.c
  src/display_task.c
)
target_include_directories(app PRIVATE src)
