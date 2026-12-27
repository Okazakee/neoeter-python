add_executable(test_eterpythonlib
    test_eterpythonlib.cpp
)

add_executable(test_python_eterpythonlib_api
    test_python_eterpythonlib_api.cpp
)

target_link_libraries(test_eterpythonlib
    PRIVATE
        neoeter_python_bindings
        neoeter_python_host
        neoeter_render
        neoeter_model_grn
        neoeter_effect
        neoeter_io
        neoeter_platform_base
        ${PYTHON_LIBRARIES}
        util
        dl
)

target_link_libraries(test_python_eterpythonlib_api
    PRIVATE
        neoeter_python_bindings
        neoeter_python_host
        ${PYTHON_LIBRARIES}
        util
        dl
)

target_include_directories(test_eterpythonlib
    PRIVATE
        ${NEOETER_PYTHON_INCLUDE_DIR}
        ${NEOETER_PYTHON_INCLUDE_DIR}/neoeter_python_bindings
        ${NEOETER_PYTHON_INCLUDE_DIR}/python2.7
)

if(UNIX)
    target_compile_definitions(test_eterpythonlib PRIVATE OPENMT2_PLATFORM_LINUX=1 OPENMT2_RENDERER_GL=1 OPENMT2_SDL_WINDOW=1 _GNU_SOURCE)
    target_compile_options(test_eterpythonlib PRIVATE -Wno-register)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(test_eterpythonlib PRIVATE -Wno-macro-redefined)
    endif()
endif()

add_test(NAME EterPythonLib_SmokeTests COMMAND test_eterpythonlib)
add_test(NAME test_python_eterpythonlib_api
    COMMAND test_python_eterpythonlib_api
        ${CMAKE_CURRENT_SOURCE_DIR}/data/python_api_eterpythonlib.txt
)
# E07 gating: the same pinning in testroom mode (fresh process, mode frozen by
# the initializer), where the gated wndMgr.Run* entry points exist.
add_test(NAME test_python_eterpythonlib_api_testroom
    COMMAND test_python_eterpythonlib_api
        ${CMAKE_CURRENT_SOURCE_DIR}/data/python_api_eterpythonlib_testroom.txt
        --testroom
)

# UI regression harness: runs synthetic fixtures, snapshots the native
# CWindowManager window tree as canonical JSON and compares against the
# committed goldens. The snapshot is runtime-agnostic.
add_executable(test_ui_regression
    test_ui_regression.cpp
)

target_link_libraries(test_ui_regression
    PRIVATE
        neoeter_python_bindings
        neoeter_python_host
        neoeter_render
        neoeter_model_grn
        neoeter_effect
        neoeter_io
        neoeter_platform_base
        ${PYTHON_LIBRARIES}
        util
        dl
)

target_include_directories(test_ui_regression
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${NEOETER_PYTHON_INCLUDE_DIR}
        ${NEOETER_PYTHON_INCLUDE_DIR}/neoeter_python_bindings
        ${NEOETER_PYTHON_INCLUDE_DIR}/python2.7
)

if(UNIX)
    target_compile_definitions(test_ui_regression PRIVATE OPENMT2_PLATFORM_LINUX=1 OPENMT2_RENDERER_GL=1 OPENMT2_SDL_WINDOW=1 _GNU_SOURCE)
    target_compile_options(test_ui_regression PRIVATE -Wno-register)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(test_ui_regression PRIVATE -Wno-macro-redefined)
    endif()
endif()

target_compile_definitions(test_ui_regression PRIVATE
    UI_FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures/ui"
    UI_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/ui"
)

add_test(NAME ui_regression COMMAND test_ui_regression)

# TA.1: shared test helpers and always-on asserts (tests/support/TestAssert.h)
foreach(_test_target test_eterpythonlib test_python_eterpythonlib_api test_ui_regression)
    target_include_directories(${_test_target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_options(${_test_target} PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)
endforeach()

# .NET parity: the same fixtures through the CoreCLR scripting runtime. Defined
# only when neoeter-dotnet is part of the build.
if(TARGET neoeter_dotnet_host)
    add_executable(test_ui_regression_dotnet
        test_ui_regression_dotnet.cpp
    )

    target_link_libraries(test_ui_regression_dotnet
        PRIVATE
            neoeter_python_bindings
            neoeter_dotnet_host
            neoeter_render
            neoeter_model_grn
            neoeter_effect
            neoeter_io
            neoeter_platform_base
            util
            dl
    )

    target_include_directories(test_ui_regression_dotnet
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${NEOETER_PYTHON_INCLUDE_DIR}
            ${NEOETER_PYTHON_INCLUDE_DIR}/neoeter_python_bindings
    )

    if(UNIX)
        target_compile_definitions(test_ui_regression_dotnet PRIVATE OPENMT2_PLATFORM_LINUX=1 OPENMT2_RENDERER_GL=1 OPENMT2_SDL_WINDOW=1 _GNU_SOURCE)
        target_compile_options(test_ui_regression_dotnet PRIVATE -Wno-register)
    endif()

    target_compile_options(test_ui_regression_dotnet PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)

    add_dependencies(test_ui_regression_dotnet neoeter_dotnet_uifixtures)

    add_test(NAME ui_regression_dotnet
        COMMAND test_ui_regression_dotnet
            "${NEOETER_DOTNET_OUTPUT_DIR}"
            "${NEOETER_DOTNET_UIFIXTURES_DLL}"
            "${CMAKE_CURRENT_SOURCE_DIR}/golden/ui"
    )
    set_tests_properties(ui_regression_dotnet PROPERTIES ENVIRONMENT "DOTNET_ROOT=${NEOETER_DOTNET_ROOT}")
endif()
