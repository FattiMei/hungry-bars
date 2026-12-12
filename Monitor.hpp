#ifndef __MONITOR_HPP__
#define __MONITOR_HPP__


#include <chrono>
#include <ostream>
#include <optional>


void print_duration  (std::ostream &out, std::chrono::duration<double> delta_t);
void print_percentage(std::ostream &out, double percentage);
void print_bar       (std::ostream &out, double percentage, int n_bar_elements);


class ProgressMonitor {
	using Clock     = std::chrono::steady_clock;
	using TimePoint = std::chrono::time_point<Clock>;
	using TimeDelta = std::chrono::duration<double>;

public:
	ProgressMonitor(
		std::size_t total_elements,
		TimeDelta   update_interval,
		std::size_t loop_divisions = 1UL,
		double      alpha = 0.25
	);

	bool update();

	std::size_t              get_progress() const;
	double                   get_progress_percentage() const;
	std::optional<TimeDelta> get_eta() const;

private:
	const std::size_t m_total_elements;
	const TimeDelta   m_update_interval;
	const std::size_t m_loop_divisions;

	std::size_t m_completed_elements;
	std::size_t m_modulo_counter;
	std::optional<TimeDelta> m_eta;
	const double m_alpha;

	TimePoint m_last_tp;
	std::size_t m_updates_since_last_tp;
};


#endif // __MONITOR_HPP__

