set(test_exe "test")

add_executable(${test_exe} measure_overhead.cpp)
target_link_libraries(${test_exe} PRIVATE Monitor)

find_package(pmt)
if (pmt_FOUND)
	target_compile_definitions(${test_exe} PUBLIC PMT_SUPPORT=1)
	target_link_libraries(${test_exe} PRIVATE pmt)
else ()
	message(WARNING "PMT not found, won't be able to measure energy")
endif ()

