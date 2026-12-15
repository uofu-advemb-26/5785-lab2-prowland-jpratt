add_executable(mytest test.c unity_config.c)

target_link_libraries(mytest PRIVATE
  pico_stdlib
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  unity
)

# The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
# variable will be set and the wireless libraries added.
if(PICO_CYW43_SUPPORTED)
    target_link_libraries(mytest PRIVATE
        pico_cyw43_arch_none
    )
endif()

# Modify the below lines to enable/disable output over UART/USB.
# These are mutually exclusive, only set one.
pico_enable_stdio_uart(mytest 1)
pico_enable_stdio_usb(mytest 0)

# This will speed up the simulation, since data won't be copied from the flash controller.
# It does make the binary non-persistent on a real microcontroller.
# pico_set_binary_type(mytest no_flash)

find_program(RENODE renode
# This is extra stuff so it can find the mac installation paths.
 NAMES macos_run.command Renode.exe
 PATHS /Applications/Renode.app/Contents/MacOS)

set(RENODE_FLAGS
  --disable-xwt
  --port -2
  --pid-file renode.pid
  --console
  )

add_test(NAME simulate_mytest COMMAND
    ${RENODE}
     ${RENODE_FLAGS}
    -e "$ELF=@$<TARGET_FILE:mytest>; $WORKING=@${CMAKE_SOURCE_DIR}; include @${CMAKE_SOURCE_DIR}/simulate.resc; start"
    )


find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(flash_test ${PICOTOOL} load -f $<TARGET_FILE:mytest> DEPENDS mytest)
# Braces quote the ELF path for OpenOCD's Tcl parser, so paths with spaces work.
add_custom_target(openocd_test ${OPENOCD} ${OPENOCD_SEARCH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program {$<TARGET_FILE:mytest>} verify reset exit" DEPENDS mytest VERBATIM)


# Toggle case test
add_executable(toggle_case_test toggle_case_test.c unity_config.c ../src/toggle_case.c)

target_link_libraries(toggle_case_test PRIVATE
  pico_stdlib
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  unity
)

if (PICO_CYW43_SUPPORTED)
  target_link_libraries(toggle_case_test PRIVATE pico_cyw43_arch_none)
endif()
  
pico_enable_stdio_uart(toggle_case_test 1)                                                                                                                            
pico_enable_stdio_usb(toggle_case_test 0)

add_test(NAME simulate_toggle_case_test COMMAND 
${RENODE}
${RENODE_FLAGS}
  -e "$ELF=@$<TARGET_FILE:toggle_case_test>; $WORKING=@${CMAKE_SOURCE_DIR}; include @${CMAKE_SOURCE_DIR}/simulate.resc; start"
)

add_custom_target(flash_toggle_case_test ${PICOTOOL} load -f $<TARGET_FILE:toggle_case_test> DEPENDS toggle_case_test)
add_custom_target(openocd_toggle_case_test ${OPENOCD} ${OPENOCD_SEARCH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program {$<TARGET_FILE:toggle_case_test>} verify reset exit" DEPENDS toggle_case_test VERBATIM)

# Toggle blink test
add_executable(toggle_blink_test toggle_blink_test.c unity_config.c ../src/toggle_blink.c)
  
target_link_libraries(toggle_blink_test PRIVATE
  pico_stdlib
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  unity
) 

if (PICO_CYW43_SUPPORTED)
  target_link_libraries(toggle_blink_test PRIVATE pico_cyw43_arch_none)
endif()

pico_enable_stdio_uart(toggle_blink_test 1)
pico_enable_stdio_usb(toggle_blink_test 0)

add_test(NAME simulate_toggle_blink_test COMMAND ${RENODE} ${RENODE_FLAGS} -e "$ELF=@$<TARGET_FILE:toggle_blink_test>; $WORKING=@${CMAKE_SOURCE_DIR}; include @${CMAKE_SOURCE_DIR}/simulate.resc; start")

add_custom_target(flash_toggle_blink_test ${PICOTOOL} load -f $<TARGET_FILE:toggle_blink_test> DEPENDS toggle_blink_test)
add_custom_target(openocd_toggle_blink_test ${OPENOCD} ${OPENOCD_SEARCH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program {$<TARGET_FILE:toggle_blink_test>} verify reset exit" DEPENDS toggle_blink_test VERBATIM)