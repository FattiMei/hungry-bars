#include <limits>
#include <vector>
#include <iostream>
#include "transmute.h"


bool predicate(uint32_t x) {
	return x == transmute_f32_to_u32(transmute_u32_to_f32(x));
}


int main(void) {
	std::vector<uint64_t> failed{};
	constexpr uint64_t inf { 0 };
	constexpr uint64_t sup { std::numeric_limits<uint32_t>::max() };

	for (uint64_t i = inf; i <= sup; ++i) {
		const bool p = predicate(static_cast<uint32_t>(i));

		if (not p) {
			failed.push_back(i);
		}
	}

	if (failed.empty()) {
		std::cout << "The predicate holds for all u32" << std::endl;
	} else {
		std::cout << "The predicate doesn't hold" << std::endl;
	}

	return 0;
}

