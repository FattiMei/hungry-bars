#include "Monitor.hpp"
#include <cmath>
#include <format>
#include <cassert>
#include <sstream>


std::string
format_duration(std::chrono::duration<double> delta_t) {
	constexpr std::size_t SECONDS_IN_A_MINUTE = 60;
	constexpr std::size_t SECONDS_IN_AN_HOUR  = 60  * SECONDS_IN_A_MINUTE;
	constexpr std::size_t SECONDS_IN_A_DAY    = 24  * SECONDS_IN_AN_HOUR;
	constexpr std::size_t SECONDS_IN_A_YEAR   = 365 * SECONDS_IN_A_DAY;

	std::basic_ostringstream<char> out;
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
		// this removes the -0.0 case
		p = std::abs(p);

		// this could be replaced by a string_stream operation
		// removing the need of std::format
		const std::string formatted_number = std::format("{:.2f}", p);
		assert(formatted_number.length() >= 3);

		return formatted_number.substr(0, 4);
	}

	return std::format("{}", p);
}


std::string
format_bar(double percentage, int bar_elements) {
	constexpr char BLANK = '.';
	constexpr char FILL  = '#';

	std::string buf;
	buf.reserve(bar_elements + 2);
	std::basic_ostringstream<char> out(std::move(buf));

	out << '[';

	const int threshold = static_cast<int>(std::floor(percentage * bar_elements / 100.0));
	for (int i = 0; i < bar_elements; ++i) {
		const char c = (i < threshold) ? FILL : BLANK;
		out << c;
	}

	out << ']';

	return out.str();
}


ProgressMonitor::ProgressMonitor(
	std::size_t total_elements,
	TimeDelta update_interval,
	std::size_t loop_divisions,
	double alpha)

	: m_total_elements(total_elements)
	, m_update_interval(update_interval)
	, m_loop_divisions(loop_divisions)
	, m_completed_elements(0)
	, m_modulo_counter(m_loop_divisions)
	, m_eta(std::nullopt)
	, m_alpha(alpha)
	, m_last_tp(Clock::now())
	, m_clicks_since_last_tp(0) {
}


bool
ProgressMonitor::update() {
	++m_completed_elements;
	++m_clicks_since_last_tp;

	if (--m_modulo_counter == 0) {
		m_modulo_counter = m_loop_divisions;

		const TimePoint tp = Clock::now();
		const TimeDelta delta_t = tp - m_last_tp;

		if (delta_t >= m_update_interval) {
			const double items_per_second = m_clicks_since_last_tp / delta_t.count();
			const uint64_t items_left = m_total_elements - m_completed_elements;
			const TimeDelta eta { items_left / items_per_second };

			if (m_eta.has_value()) {
				m_eta = m_alpha*eta + (1.0-m_alpha)*(*m_eta);
			} else {
				m_eta = eta;
			}

			m_last_tp = tp;
			m_clicks_since_last_tp = 0;

			return true;
		}
	}

	return false;
}


std::size_t
ProgressMonitor::get_progress() const {
	return m_completed_elements;
}


double
ProgressMonitor::get_progress_percentage() const {
	return 100.0 * static_cast<double>(m_completed_elements) / static_cast<double>(m_total_elements);
}


std::optional<ProgressMonitor::TimeDelta>
ProgressMonitor::get_eta() const {
	return m_eta;
}

