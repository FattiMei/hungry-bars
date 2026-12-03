#include <limits>
#include <iostream>

#define PROCESS_MONITOR_IMPL
#include "ProcessMonitor.hpp"


bool is_palindrome(uint32_t x) {
	uint32_t y = 0;

	int i = 0;
	do {
		y = (y << 1) | (x & 1);

		++i;
		x = x >> 1;
	} while (i < 32 and x > 0);

	return x == y;
}


int main(void) {
	constexpr uint64_t inf { 0 };
	constexpr uint64_t sup { std::numeric_limits<uint32_t>::max() };
	constexpr uint64_t total_elements_to_be_processed { sup - inf };
	uint64_t n_palindrome_numbers = 0;

	ProcessMonitor monitor(
		total_elements_to_be_processed,
		2.0f,
		1000,
		false
	);

	monitor.start();
	for (uint64_t i = inf; i <= sup; ++i) {
		if (is_palindrome(static_cast<uint32_t>(i))) {
			++n_palindrome_numbers;
		}

		monitor.update();
	}
	monitor.stop();

	std::cout << "There are " << n_palindrome_numbers << " in 32-bit unsigned integers" << std::endl;

	return 0;
}

