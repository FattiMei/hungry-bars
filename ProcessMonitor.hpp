#ifndef __PROCESS_MONITOR_HPP__
#define __PROCESS_MONITOR_HPP__


#include <chrono>


// I won't template this class on the clock type, let's just
// use `steady_clock`
class ProcessMonitor {
	using Clock = std::chrono::steady_clock;
	using TimePoint = std::chrono::time_point<Clock>;

	public:
		ProcessMonitor(
			uint64_t total_elements,
			float update_time_seconds,
			uint64_t loop_divisions = 1UL,
			bool tune_loop_divisions = false
		);

		// here I should have a `semaphore` logic to enforce
		// the correct use of this class...
		void start();
		void update();
		void stop();

	private:
		const uint64_t m_total_elements;
		const float m_update_time_seconds;
		uint64_t m_loop_divisions;
		const bool m_tune_loop_divisions;

		TimePoint m_first_measurement;
		TimePoint m_last_measurement;
		uint64_t m_updates;
		uint64_t m_updates_local;
		uint64_t m_modulo_counter;
};


#ifdef PROCESS_MONITOR_IMPL

#include <format>
#include <iostream>


ProcessMonitor::ProcessMonitor(
	uint64_t total_elements,
	float update_time_seconds,
	uint64_t loop_divisions,
	bool tune_loop_divisions)

	: m_total_elements(total_elements)
	, m_update_time_seconds(update_time_seconds)
	, m_loop_divisions(loop_divisions)
	, m_tune_loop_divisions(tune_loop_divisions) {
}


void ProcessMonitor::start() {
	m_first_measurement = ProcessMonitor::Clock::now();
	m_last_measurement = m_first_measurement;

	m_updates = 0;
	m_updates_local = 0;
	m_modulo_counter = m_loop_divisions;
}


void ProcessMonitor::update() {
	++m_updates;
	++m_updates_local;

	if (--m_modulo_counter == 0) {
		m_modulo_counter = m_loop_divisions;

		const ProcessMonitor::TimePoint now = ProcessMonitor::Clock::now();
		const std::chrono::duration<float> delta_t = now - m_last_measurement;

		if (delta_t.count() > m_update_time_seconds) {
			const auto progress_percentage = (m_updates * 100) / m_total_elements;

			// this class could be templated on the strategy for estimating the ETA
			// for now I will just extrapolate the last window
			const float rate_items_per_second = m_updates_local / delta_t.count();
			const uint64_t items_left = m_total_elements - m_updates;
			const float eta_seconds = items_left / rate_items_per_second;
			const std::chrono::duration<float> eta(eta_seconds);

			std::cout
				<< std::format("[{}/{}] {}\% ETA: {:%T}", m_updates, m_total_elements, progress_percentage, eta)
				<< std::endl;

			m_last_measurement = now;
			m_updates_local = 0;
		}
	}
}


void ProcessMonitor::stop() {
	const ProcessMonitor::TimePoint now = ProcessMonitor::Clock::now();
	const std::chrono::duration<float> total_runtime = now - m_first_measurement;

	std::cout
		<< std::format("Processed {} elements in {:%T}", m_updates, total_runtime)
		<< std::endl;
}


#endif // PROCESS_MONITOR_IMPL
#endif // __PROCESS_MONITOR_HPP__

