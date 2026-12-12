#include <chrono>
#include <limits>
#include <iostream>
#include "Monitor.hpp"

#if PMT_SUPPORT
#include <pmt.h>
#endif


constexpr auto NEVER = std::chrono::duration<double>(std::numeric_limits<double>::infinity());


// This program is designed to test the overhead of the monitoring process
// I explicitly leave out the ETA estimation logic as:
//   1. I can control the frequency at which is performed
//   2. I'm happy to spend that CPU time to inform the user
//
// I'm worried that a poor choice of loop divisions will introduce too much
// overhead, hence I'm measuring it. Later versions of `ProgressMonitor`
// could dynamically scale the loop divisions
int main(int argc, char* argv[]) {
	if (argc != 3) {
		std::cerr << "Usage: test <total elements : u64> <loop divisions: u64>" << std::endl;
		return 1;
	}

	const std::size_t N = std::atoll(argv[1]);
	const std::size_t k = std::atoll(argv[2]);
	if (k == 0) {
		std::cerr << "Loop divisions must be greater than zero" << std::endl;
		return 1;
	}
	const std::size_t monitor_updates = N / k;

	ProgressMonitor monitor(N, NEVER, k);
	std::size_t log_counter = 0;

#if PMT_SUPPORT
	std::unique_ptr<pmt::PMT> sensor = pmt::rapl::Rapl::Create();
	const auto sensor_start_state = sensor->Read();
#endif

	// I'm using a clock internal to the application to remove as much overhead as possible
	const auto t_start = std::chrono::steady_clock::now();
	for (std::size_t i = 0; i < N; ++i) {
		// I'm relying on the fact that the Monitor class is defined
		// in another translation unit, so the compiler can't tell
		// if `monitor.update()` has some side effects and doesn't
		// DCE this instruction
		const bool needs_log = monitor.update();

		if (needs_log) {
			++log_counter;
		}
	}
	const auto t_end = std::chrono::steady_clock::now();
	const std::chrono::duration<double> delta_t = t_end - t_start;

#if PMT_SUPPORT
	const auto sensor_end_state = sensor->Read();
	const auto energy = sensor->joules(sensor_start_state, sensor_end_state);
#endif

	// This information will be collected by a python script
	// I fancy JSON for the output format instead of a CSV
	std::cout
		<< "{"                                            << "\n"
		<< "\t  \"loop_divisions\" : " << k               << "\n"
		<< "\t, \"monitor_updates\": " << monitor_updates << "\n"
		<< "\t, \"total_time_s\"   : " << delta_t.count() << "\n"
#if PMT_SUPPORT
		<< "\t, \"energy_joules\"  : " << energy          << "\n"
#endif
		<< "}"
		<< std::endl;

	return 0;
}

