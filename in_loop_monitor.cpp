#include <chrono>
#include <limits>
#include <vector>
#include <cassert>
#include <iostream>
#include "transmute.h"


bool predicate(uint32_t x) {
	return x == transmute_f32_to_u32(transmute_u32_to_f32(x));
}


int main(void) {
	using Clock = std::chrono::steady_clock;
	using TimePoint = std::chrono::time_point<Clock>;

	std::vector<uint64_t> failed{};
	constexpr uint64_t inf { 0 };
	constexpr uint64_t sup { std::numeric_limits<uint32_t>::max() };

	int loop_division = 100;
	int k = loop_division;
	TimePoint last_measurement = Clock::now();

	for (uint64_t i = inf; i <= sup; ++i) {
		// business logic
		const bool p = predicate(static_cast<uint32_t>(i));
		if (not p) {
			assert(false);
			failed.push_back(i);
		}

		// monitoring logic
		if(--k == 0) {
			const TimePoint now = Clock::now();
			const std::chrono::duration<double> delta_t = now - last_measurement;

			if (delta_t.count() > 2.0f) {
				last_measurement = now;
				std::cout << "[" << i << "/" << sup << "]" << std::endl;
			}

			// we could dynamically scale `loop_division` such to control the
			// frequency we perform the update logic
			k = loop_division;
		}

		assert(k >= 0);
	}

	if (failed.empty()) {
		std::cout << "The predicate holds for all u32" << std::endl;
	} else {
		std::cout << "The predicate doesn't hold" << std::endl;
	}

	return 0;
}

