
add_executable(dod-dll-test
    main.cpp
    ${CMAKE_SOURCE_DIR}/main.cpp
    orig_dll.hpp
)

target_compile_features(dod-dll-test PUBLIC cxx_std_17)

add_custom_target(run-dod-dll-test VERBATIM
    COMMAND "$<TARGET_FILE:dod-dll-test>" "${OUTPUT_DLL_PATH}"
)
