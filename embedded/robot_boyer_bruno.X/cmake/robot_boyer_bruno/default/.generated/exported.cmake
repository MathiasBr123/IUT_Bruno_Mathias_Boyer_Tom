set(DEPENDENT_MP_BIN2HEXrobot_boyer_bruno_default_PPEOXiNz "/Applications/microchip/xc16/v2.10/bin/xc16-bin2hex")
set(DEPENDENT_DEPENDENT_TARGET_ELFrobot_boyer_bruno_default_PPEOXiNz ${CMAKE_CURRENT_LIST_DIR}/../../../../out/robot_boyer_bruno/default.elf)
set(DEPENDENT_TARGET_DIRrobot_boyer_bruno_default_PPEOXiNz ${CMAKE_CURRENT_LIST_DIR}/../../../../out/robot_boyer_bruno)
set(DEPENDENT_BYPRODUCTSrobot_boyer_bruno_default_PPEOXiNz ${DEPENDENT_TARGET_DIRrobot_boyer_bruno_default_PPEOXiNz}/${sourceFileNamerobot_boyer_bruno_default_PPEOXiNz}.s)
add_custom_command(
    OUTPUT ${DEPENDENT_TARGET_DIRrobot_boyer_bruno_default_PPEOXiNz}/${sourceFileNamerobot_boyer_bruno_default_PPEOXiNz}.s
    COMMAND ${DEPENDENT_MP_BIN2HEXrobot_boyer_bruno_default_PPEOXiNz} ${DEPENDENT_DEPENDENT_TARGET_ELFrobot_boyer_bruno_default_PPEOXiNz} --image ${sourceFileNamerobot_boyer_bruno_default_PPEOXiNz} ${addressrobot_boyer_bruno_default_PPEOXiNz} ${moderobot_boyer_bruno_default_PPEOXiNz} -mdfp=/Users/mathias/.mchp_packs/Microchip/dsPIC33E-GM-GP-MC-GU-MU_DFP/1.6.297/xc16 
    WORKING_DIRECTORY ${DEPENDENT_TARGET_DIRrobot_boyer_bruno_default_PPEOXiNz}
    DEPENDS ${DEPENDENT_DEPENDENT_TARGET_ELFrobot_boyer_bruno_default_PPEOXiNz})
add_custom_target(
    dependent_produced_source_artifactrobot_boyer_bruno_default_PPEOXiNz 
    DEPENDS ${DEPENDENT_TARGET_DIRrobot_boyer_bruno_default_PPEOXiNz}/${sourceFileNamerobot_boyer_bruno_default_PPEOXiNz}.s
    )
