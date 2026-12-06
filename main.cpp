#include <format>
#include <limits>
#include <cassert>
#include <sstream>
#include <iostream>
#include "Monitor.hpp"


std::string
format_duration(std::chrono::duration<double> delta_t) {
	constexpr std::size_t SECONDS_IN_A_MINUTE = 60;
	constexpr std::size_t SECONDS_IN_AN_HOUR  = 60  * SECONDS_IN_A_MINUTE;
	constexpr std::size_t SECONDS_IN_A_DAY    = 24  * SECONDS_IN_AN_HOUR;
	constexpr std::size_t SECONDS_IN_A_YEAR   = 365 * SECONDS_IN_A_DAY;

	std::basic_stringstream<char> out;
	std::size_t seconds = static_cast<std::size_t>(delta_t.count());

	if (seconds >= SECONDS_IN_A_YEAR) {
		// For some combinatorial tasks, it's possible that an ETA exceeds the year
		// I won't ever complete such tasks, but I decided to add this case anyways
		// because I want to inform the user about the time scale of his computation
		const auto years = seconds / SECONDS_IN_A_YEAR;
		out << years << "y ";
		seconds -= years * SECONDS_IN_A_YEAR;
	}

	if (seconds >= SECONDS_IN_A_DAY) {
		const auto days = seconds / SECONDS_IN_A_DAY;
		out << days << "d ";
		seconds -= days * SECONDS_IN_A_DAY;
	}

	if (seconds >= SECONDS_IN_AN_HOUR) {
		const auto hours = seconds / SECONDS_IN_AN_HOUR;
		out << hours << "h ";
		seconds -= hours * SECONDS_IN_AN_HOUR;
	}

	if (seconds >= SECONDS_IN_A_MINUTE) {
		const auto minutes = seconds / SECONDS_IN_A_MINUTE;
		out << minutes << "m ";
		seconds -= minutes * SECONDS_IN_A_MINUTE;
	}

	out << seconds << "s";

	return out.str();
}


std::string
format_percentage(double p) {
	if (p >= 0.0 and p <= 100.0) {
		const std::string formatted_number = std::format("{:.2f}", p);
		assert(formatted_number.length() >= 3);

		return formatted_number.substr(0, 4);
	}

	return std::format("{}", p);
}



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
			std::cout
				<< std::format("Completed {} \% - ETA {}",
				               format_percentage(monitor.get_progress_percentage()),
				               format_duration(*monitor.get_eta()))
				<< std::endl;
		}
	}

	std::cout
		<< std::format("There are {} in 32-bit unsigned integers", n_palindrome_numbers)
		<< std::endl;

	return 0;
}

