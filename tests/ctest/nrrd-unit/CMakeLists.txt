# tests/ctest/nrrd-unit/CMakeLists.txt: Unit tests for nrrd + air + biff
# test_harness.h lives in this directory
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# --- Tests that do NOT need a tmp dir ---

teem_create_test_bin(nrrd_unit_air test_air.c)
teem_add_test(nrrd_unit_air)

teem_create_test_bin(nrrd_unit_lifecycle test_lifecycle.c)
teem_add_test(nrrd_unit_lifecycle)

teem_create_test_bin(nrrd_unit_iostate test_iostate.c)
teem_add_test(nrrd_unit_iostate)

teem_create_test_bin(nrrd_unit_validation test_validation.c)
teem_add_test(nrrd_unit_validation)

teem_create_test_bin(nrrd_unit_axis_info test_axis_info.c)
teem_add_test(nrrd_unit_axis_info)

teem_create_test_bin(nrrd_unit_space test_space.c)
teem_add_test(nrrd_unit_space)

teem_create_test_bin(nrrd_unit_keyvalue test_keyvalue.c)
teem_add_test(nrrd_unit_keyvalue)

teem_create_test_bin(nrrd_unit_comment test_comment.c)
teem_add_test(nrrd_unit_comment)

teem_create_test_bin(nrrd_unit_types test_types.c)
teem_add_test(nrrd_unit_types)

teem_create_test_bin(nrrd_unit_ieee754 test_ieee754.c USE_TMPDIR)
teem_add_test(nrrd_unit_ieee754)

teem_create_test_bin(nrrd_unit_memory_safety test_memory_safety.c)
teem_add_test(nrrd_unit_memory_safety)

# --- Tests that need a tmp dir for file I/O ---

teem_create_test_bin(nrrd_unit_encoding test_encoding.c USE_TMPDIR)
teem_add_test(nrrd_unit_encoding)

teem_create_test_bin(nrrd_unit_edge_cases test_edge_cases.c USE_TMPDIR)
teem_add_test(nrrd_unit_edge_cases)

teem_create_test_bin(nrrd_unit_roundtrip test_nrrd_roundtrip.c USE_TMPDIR)
teem_add_test(nrrd_unit_roundtrip)
