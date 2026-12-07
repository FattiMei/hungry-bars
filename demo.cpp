#include <limits>
#include <iostream>
#include "Monitor.hpp"


bool is_palindrome(const uint32_t x) {
	uint32_t x_bits = x;
	uint32_t y = 0;

	int i = 0;
	do {
		y = (y << 1) | (x_bits & 1);

		++i;
		x_bits = x_bits >> 1;
	} while (i < 32 and x_bits > 0);

	return x == y;
}


// this was obtained by reverse engineering the st terminal
// thank you @lechebs
const char* DELETE_LINE_SEQ = "\033[M\r";


// This demo program counts how many 32-bit unsigned integers are palindrome (in base 2).
// Uses the ProgressMonitor class to inform the user about the progress and estimated time to completion.
int main(void) {
	constexpr uint64_t inf { 0 };
	constexpr uint64_t sup { std::numeric_limits<uint32_t>::max() };
	constexpr uint64_t total_elements_to_be_processed { sup - inf };
	uint64_t n_palindrome_numbers = 0;

	ProgressMonitor monitor(
		total_elements_to_be_processed,
		std::chrono::duration<double>(2.0),
		10000
	);

	for (uint64_t i = inf; i <= sup; ++i) {
		if (is_palindrome(static_cast<uint32_t>(i))) {
			++n_palindrome_numbers;
		}

		const bool log = monitor.update();
		if (log) {
			const auto p = monitor.get_progress_percentage();

			std::cout << DELETE_LINE_SEQ;
			print_bar(std::cout, p, 20);
			std::cout << " ";
			print_percentage(std::cout, p);
			std::cout << " - ETA ";
			print_duration(std::cout, *monitor.get_eta());

			std::flush(std::cout);
		}
	}

	std::cout
		<< "\nThere are " << n_palindrome_numbers << " palindromes in u32"
		<< std::endl;

	return 0;
}

