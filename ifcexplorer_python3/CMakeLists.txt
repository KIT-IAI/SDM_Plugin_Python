cmake_minimum_required(VERSION 3.25)

project(ifcexplorer_python3)

set(Python3_FIND_REGISTRY NEVER)
set(Python3_FIND_STRATEGY LOCATION)

# copy scripts
set(IFCEXPLORER_PYTHON3_COPY_SCRIPTS TRUE CACHE BOOL "copy scripts to output directory")

if (IFCEXPLORER_PYTHON3_COPY_SCRIPTS)
    file(GLOB_RECURSE SCRIPT_FILES ${CMAKE_CURRENT_SOURCE_DIR}/scripts/*.py ${CMAKE_CURRENT_SOURCE_DIR}/scripts/*.pyi)
    add_custom_target(ifcexplorer_python3_scripts
            DEPENDS ${SCRIPT_FILES} COMMAND_EXPAND_LISTS
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/scripts $<TARGET_FILE_DIR:ifcexplorer_python3>/scripts
            )
endif()

# build plugin
find_package(wxWidgets CONFIG REQUIRED)
find_package(Python3 COMPONENTS Interpreter Development REQUIRED)
find_package(zip CONFIG REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

add_library(ifcexplorer_python3 SHARED
        src/PluginPython3.cpp
        src/PluginPython3.hpp
        src/ModuleDocument.cpp
        src/ModuleDocument.hpp
        src/IfcDBState.hpp
        src/PythonAction.cpp
        src/PythonAction.hpp
        src/Interpreter.cpp
        src/Interpreter.hpp
        src/PluginState.hpp
        src/PluginModule.hpp
        src/PluginModule.cpp
        src/Population.hpp
        src/IfcDBModule.cpp
        src/IfcDBModule.hpp
        src/InterpreterError.hpp
        src/InterpreterError.cpp
        src/Entity.hpp
        src/Entity.cpp
        src/Geometry.hpp
        src/Geometry.cpp
        src/Relation.hpp
        src/Relation.cpp
        src/EntityType.hpp
        src/EntityType.cpp
        src/Property.cpp
        src/VenvAction.cpp
        src/VenvAction.hpp
        src/StandaloneScript.cpp
        src/PythonPluginManifest.hpp
        src/fs.hpp
        src/ManifestAction.cpp
        src/ManifestAction.hpp
        src/Material.cpp
        src/venvDlg.h
        src/venvDlg.cpp
        src/venvDlgImpl.h
        src/venvDlgImpl.cpp
        src/Face.hpp
        src/Face.cpp
        src/Polyline.hpp
        src/Polyline.cpp
	      src/PopulationObserverBinding.cpp
        src/GlobalPyState.h
        src/GlobalPyStates.cpp)

target_link_libraries(ifcexplorer_python3 PRIVATE ifcexplorer_plugin Python3::Python stdutils ifcdb)
target_link_libraries(ifcexplorer_python3 PRIVATE wx::core wx::base zip::zip pybind11::embed)
target_compile_features(ifcexplorer_python3 PRIVATE cxx_std_17)
add_dependencies(ifcexplorer_python3 ifcexplorer_python3_scripts)

set(IFCEXPLORER_PYTHON3_TESTS_ENABLED FALSE CACHE BOOL "ifcexplorer_python3 tests enabled")

if (IFCEXPLORER_PYTHON3_TESTS_ENABLED)
    find_package(Catch2 CONFIG REQUIRED)

    add_executable(test_ifcexplorer_python3 src/tests/test_plugin.cpp)
    target_link_libraries(test_ifcexplorer_python3 PRIVATE ifcexplorer_plugin Catch2::Catch2 Catch2::Catch2WithMain)

    add_dependencies(test_ifcexplorer_python3 ifcexplorer_python3)

    add_test(NAME test_ifcexplorer_python3 COMMAND test_ifcexplorer_python3)
endif(IFCEXPLORER_PYTHON3_TESTS_ENABLED)

get_filename_component(EMBED_PYTHON_HOME ${Python3_EXECUTABLE} DIRECTORY)

foreach (PYTHON_RUNTIME_LIBRARY ${Python3_RUNTIME_LIBRARY_DIRS})
    if (PYTHON_RUNTIME_LIBRARY MATCHES "^${CMAKE_SOURCE_DIR}/.+")
        set(PYD_DIRECTORY ${PYTHON_RUNTIME_LIBRARY})
    endif ()
endforeach ()

if (!PYD_DIRECTORY)
    message(FATAL_ERROR "could not find .pyd files")
endif ()

add_custom_command(TARGET ifcexplorer_python3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/lib
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/tools
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/bin
        COMMAND_EXPAND_LISTS)

add_custom_command(TARGET ifcexplorer_python3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${EMBED_PYTHON_HOME}/Lib
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/Lib
        COMMAND_EXPAND_LISTS)

add_custom_command(TARGET ifcexplorer_python3 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${EMBED_PYTHON_HOME}/python.exe
        ${EMBED_PYTHON_HOME}/python313.dll
        ${EMBED_PYTHON_HOME}/pythonw.exe
        ${EMBED_PYTHON_HOME}/z.dll
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/tools
        COMMAND_EXPAND_LISTS)

file(GLOB PYD_FILES ${PYD_DIRECTORY}/*.pyd ${PYD_DIRECTORY}/*.dll)
add_custom_command(TARGET ifcexplorer_python3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${PYD_FILES}
        $<TARGET_FILE_DIR:ifcexplorer_python3>/distrib/bin
)