#include "Monitor.hpp"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <cassert>


void
print_duration(std::ostream &out, std::chrono::duration<double> delta_t) {
	constexpr std::size_t SECONDS_IN_A_MINUTE = 60;
	constexpr std::size_t SECONDS_IN_AN_HOUR  = 60  * SECONDS_IN_A_MINUTE;
	constexpr std::size_t SECONDS_IN_A_DAY    = 24  * SECONDS_IN_AN_HOUR;
	constexpr std::size_t SECONDS_IN_A_YEAR   = 365 * SECONDS_IN_A_DAY;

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
}


void
print_percentage(std::ostream &out, double p) {
	if (p < 0.0 or p >= 100.0) {
		out << p << " %";
		return;
	}

	p = std::abs(p);
	std::ostringstream ss;
	ss << std::fixed << std::setprecision(2) << p;

	out << ss.str().substr(0,4) << " %";
}


void
print_bar(std::ostream &out, double percentage, int n_bar_elements) {
	constexpr char BLANK = '.';
	constexpr char FILL  = '#';
	const int threshold = static_cast<int>(std::floor(percentage * n_bar_elements / 100.0));

	out << '[';

	for (int i = 0; i < n_bar_elements; ++i) {
		const char c = (i < threshold) ? FILL : BLANK;
		out << c;
	}

	out << ']';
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
	, m_updates_since_last_tp(0) {
}


bool
ProgressMonitor::update() {
	++m_completed_elements;
	++m_updates_since_last_tp;

	if (--m_modulo_counter == 0) {
		m_modulo_counter = m_loop_divisions;

		const TimePoint tp = Clock::now();
		const TimeDelta delta_t = tp - m_last_tp;

		if (delta_t >= m_update_interval) {
			const double items_per_second = m_updates_since_last_tp / delta_t.count();
			const uint64_t items_left = m_total_elements - m_completed_elements;
			const TimeDelta eta { items_left / items_per_second };

			if (m_eta.has_value()) {
				m_eta = m_alpha*eta + (1.0-m_alpha)*(*m_eta);
			} else {
				m_eta = eta;
			}

			m_last_tp = tp;
			m_updates_since_last_tp = 0;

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

