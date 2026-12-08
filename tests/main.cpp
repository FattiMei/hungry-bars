#include <chrono>
#include <limits>
#include <iostream>
#include "Monitor.hpp"


constexpr auto NEVER = std::chrono::duration<double>(std::numeric_limits<double>::infinity());


// This program is designed to test the overhead of the monitoring process
int main(int argc, char* argv[]) {
	if (argc != 3) {
		std::cerr << "Usage: test <total elements : u64> <loop divisions: u64>" << std::endl;
		return 1;
	}

	const std::size_t N = std::atoll(argv[1]);
	const std::size_t k = std::atoll(argv[2]);

	ProgressMonitor monitor(N, NEVER, k);
	std::size_t log_counter = 0;

	// I'm using a clock internal to the application to remove as much overhead as possible
	const auto t_start = std::chrono::steady_clock::now();
	for (std::size_t i = 0; i < N; ++i) {
		const bool needs_log = monitor.update();

		if (needs_log) {
			++log_counter;
		}
	}
	const auto t_end = std::chrono::steady_clock::now();
	const std::chrono::duration<double> delta_t = t_end - t_start;

	// This information will be collected by a python script, I could use JSON
	// It's important to print log counter to prevent DCE on the monitor class
	std::cout
		<< "{\n"
		<< "\t  \"loop_divisions\": " << k               << "\n"
		<< "\t, \"total_time_s\"  : " << delta_t.count() << "\n"
		<< "\t, \"log_counter\"   : " << log_counter     << "\n"
		<< "}"
		<< std::endl;

	return 0;
}

