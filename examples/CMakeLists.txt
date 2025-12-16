function(add_example name file)
    add_avr_executable(${name} ${MICROSTD_MCU} ${MICROSTD_FCPU} ${file})

    target_link_libraries(${name} PRIVATE ${PROJECT_NAME})
    set_target_properties(${name} PROPERTIES LINKER_LANGUAGE CXX)
endfunction()


add_example("led" led/main.cpp)
