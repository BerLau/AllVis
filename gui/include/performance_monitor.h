#pragma once
#ifndef PERFORMANCE_MONITOR_H
#define PERFORMANCE_MONITOR_H

#include <chrono>
#include <string>
#include <unordered_map>
#include <iostream>
#include <memory>

namespace Performance {

class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    std::chrono::high_resolution_clock::time_point end_time;
    bool is_running;
    
public:
    Timer() : is_running(false) {}
    
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
        is_running = true;
    }
    
    void stop() {
        if (is_running) {
            end_time = std::chrono::high_resolution_clock::now();
            is_running = false;
        }
    }
    
    double get_elapsed_ms() const {
        auto end = is_running ? std::chrono::high_resolution_clock::now() : end_time;
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_time);
        return duration.count() / 1000.0;
    }
    
    double get_elapsed_us() const {
        auto end = is_running ? std::chrono::high_resolution_clock::now() : end_time;
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_time);
        return static_cast<double>(duration.count());
    }
};

class PerformanceMonitor {
private:
    struct PerformanceMetric {
        double total_time = 0.0;
        double min_time = std::numeric_limits<double>::max();
        double max_time = 0.0;
        size_t call_count = 0;
        
        void update(double time) {
            total_time += time;
            min_time = std::min(min_time, time);
            max_time = std::max(max_time, time);
            call_count++;
        }
        
        double get_average() const {
            return call_count > 0 ? total_time / call_count : 0.0;
        }
    };
    
    std::unordered_map<std::string, PerformanceMetric> metrics;
    std::unordered_map<std::string, std::unique_ptr<Timer>> active_timers;
    
public:
    void start_timer(const std::string& name) {
        auto& timer = active_timers[name];
        if (!timer) {
            timer = std::make_unique<Timer>();
        }
        timer->start();
    }
    
    void end_timer(const std::string& name) {
        auto it = active_timers.find(name);
        if (it != active_timers.end() && it->second) {
            it->second->stop();
            double elapsed = it->second->get_elapsed_ms();
            metrics[name].update(elapsed);
        }
    }
    
    void record_metric(const std::string& name, double value) {
        metrics[name].update(value);
    }
    
    void print_report() const {
        std::cout << "\n=== Performance Report ===" << std::endl;
        for (const auto& [name, metric] : metrics) {
            std::cout << name << ":" << std::endl;
            std::cout << "  Calls: " << metric.call_count << std::endl;
            std::cout << "  Total: " << metric.total_time << " ms" << std::endl;
            std::cout << "  Average: " << metric.get_average() << " ms" << std::endl;
            std::cout << "  Min: " << metric.min_time << " ms" << std::endl;
            std::cout << "  Max: " << metric.max_time << " ms" << std::endl;
            std::cout << std::endl;
        }
    }
    
    void reset() {
        metrics.clear();
        active_timers.clear();
    }
    
    double get_average_time(const std::string& name) const {
        auto it = metrics.find(name);
        return it != metrics.end() ? it->second.get_average() : 0.0;
    }
};

// RAII timer helper
class ScopedTimer {
private:
    PerformanceMonitor* monitor;
    std::string name;
    
public:
    ScopedTimer(PerformanceMonitor* mon, const std::string& timer_name) 
        : monitor(mon), name(timer_name) {
        if (monitor) monitor->start_timer(name);
    }
    
    ~ScopedTimer() {
        if (monitor) monitor->end_timer(name);
    }
};

// Global performance monitor
extern PerformanceMonitor g_performance_monitor;

// Convenient macros
#define PERF_TIMER_START(name) g_performance_monitor.start_timer(name)
#define PERF_TIMER_END(name) g_performance_monitor.end_timer(name)
#define PERF_SCOPED_TIMER(name) ScopedTimer _timer(&g_performance_monitor, name)
#define PERF_RECORD(name, value) g_performance_monitor.record_metric(name, value)

} // namespace Performance

#endif // PERFORMANCE_MONITOR_H