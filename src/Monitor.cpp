#include "Monitor.hpp"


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

