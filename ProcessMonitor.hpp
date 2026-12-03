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

		// here I should have a `semaphore` logic to enforce the correct use of this class...
		void start();
		void update();
		void stop();

	private:
		void print_formatted_duration(std::chrono::duration<float>) const;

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

#include <cmath>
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
				<< "[" << m_updates << "/" << m_total_elements << "] "
				<< "(" << progress_percentage << "%) "
				<< "ETA: ";
			this->print_formatted_duration(eta);
			std::cout << std::endl;

			m_last_measurement = now;
			m_updates_local = 0;
		}

		if (m_tune_loop_divisions) {

		}

		m_modulo_counter = m_loop_divisions;
	}
}


void ProcessMonitor::stop() {
	const ProcessMonitor::TimePoint now = ProcessMonitor::Clock::now();
	const std::chrono::duration<float> total_runtime = now - m_first_measurement;

	std::cout << "Processed " << m_updates << " elements in ";
	this->print_formatted_duration(total_runtime);
	std::cout << std::endl;
}


void ProcessMonitor::print_formatted_duration(std::chrono::duration<float> time_delta) const {
	constexpr uint32_t seconds_in_minutes = 60;
	constexpr uint32_t seconds_in_hours = seconds_in_minutes * 60;
	constexpr uint32_t seconds_in_days = seconds_in_hours * 24;

	uint32_t time_seconds = std::floor(time_delta.count());

	if (time_seconds > seconds_in_days) {
		const int days = time_seconds / seconds_in_days;
		time_seconds -= days * seconds_in_days;
		std::cout << days << "d ";
	}
	if (time_seconds > seconds_in_hours) {
		const int hours = time_seconds / seconds_in_hours;
		time_seconds -= hours * seconds_in_hours;
		std::cout << hours << "h ";
	}
	if (time_seconds > seconds_in_minutes) {
		const int minutes = time_seconds / seconds_in_minutes;
		time_seconds -= minutes * seconds_in_minutes;
		std::cout << minutes << "m ";
	}

	std::cout << time_seconds << "s";
}


#endif // PROCESS_MONITOR_IMPL
#endif // __PROCESS_MONITOR_HPP__

