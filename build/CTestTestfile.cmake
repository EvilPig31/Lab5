# CMake generated Testfile for 
# Source directory: /workspaces/Lab5
# Build directory: /workspaces/Lab5/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(LabsTests "/workspaces/Lab5/build/tests")
set_tests_properties(LabsTests PROPERTIES  _BACKTRACE_TRIPLES "/workspaces/Lab5/CMakeLists.txt;56;add_test;/workspaces/Lab5/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")
