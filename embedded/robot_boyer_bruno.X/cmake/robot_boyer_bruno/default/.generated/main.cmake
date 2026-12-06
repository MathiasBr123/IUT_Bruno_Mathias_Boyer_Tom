include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(robot_boyer_bruno_default_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix s, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_assemble)
add_library(robot_boyer_bruno_default_default_XC_DSC_assemble OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_assemble})
    robot_boyer_bruno_default_default_XC_DSC_assemble_rule(robot_boyer_bruno_default_default_XC_DSC_assemble)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_assemble>")

endif()

# Handle files with suffix S, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_assemblePreproc)
add_library(robot_boyer_bruno_default_default_XC_DSC_assemblePreproc OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_assemblePreproc})
    robot_boyer_bruno_default_default_XC_DSC_assemblePreproc_rule(robot_boyer_bruno_default_default_XC_DSC_assemblePreproc)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_assemblePreproc>")

endif()

# Handle files with suffix c, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_compile)
add_library(robot_boyer_bruno_default_default_XC_DSC_compile OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_compile})
    robot_boyer_bruno_default_default_XC_DSC_compile_rule(robot_boyer_bruno_default_default_XC_DSC_compile)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_compile>")

endif()

# Handle files with suffix s, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_dependentObject)
add_library(robot_boyer_bruno_default_default_XC_DSC_dependentObject OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_dependentObject})
    robot_boyer_bruno_default_default_XC_DSC_dependentObject_rule(robot_boyer_bruno_default_default_XC_DSC_dependentObject)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_dependentObject>")

endif()

# Handle files with suffix elf, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_bin2hex)
add_library(robot_boyer_bruno_default_default_XC_DSC_bin2hex OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_bin2hex})
    robot_boyer_bruno_default_default_XC_DSC_bin2hex_rule(robot_boyer_bruno_default_default_XC_DSC_bin2hex)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_bin2hex>")

endif()

# Handle files with suffix elf, for group default-XC-DSC
if(robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_objcopy_lss)
add_library(robot_boyer_bruno_default_default_XC_DSC_objcopy_lss OBJECT ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_objcopy_lss})
    robot_boyer_bruno_default_default_XC_DSC_objcopy_lss_rule(robot_boyer_bruno_default_default_XC_DSC_objcopy_lss)
    list(APPEND robot_boyer_bruno_default_library_list "$<TARGET_OBJECTS:robot_boyer_bruno_default_default_XC_DSC_objcopy_lss>")

endif()


# Main target for this project
add_executable(robot_boyer_bruno_default_image_PPEOXiNz ${robot_boyer_bruno_default_library_list})

set_target_properties(robot_boyer_bruno_default_image_PPEOXiNz PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY "${robot_boyer_bruno_default_output_dir}")
target_link_libraries(robot_boyer_bruno_default_image_PPEOXiNz PRIVATE ${robot_boyer_bruno_default_default_XC_DSC_FILE_TYPE_link})
# Add the link options from the rule file.
robot_boyer_bruno_default_link_rule( robot_boyer_bruno_default_image_PPEOXiNz)

# Call bin2hex function from the rule file
robot_boyer_bruno_default_bin2hex_rule(robot_boyer_bruno_default_image_PPEOXiNz)

#Add objcopy steps
robot_boyer_bruno_default_objcopy_lss_rule(robot_boyer_bruno_default_image_PPEOXiNz)

