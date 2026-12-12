"""
File: ecu_task_execution_monitor.py
Author: Gandla Bhargavi
Brief: Monitors ECU task execution time and detects deadline violations.
Date: 11-12-2026
"""

import time


class TaskStatistics:

    def __init__(self, maximum_allowed_time):
        self.maximum_allowed_time = maximum_allowed_time
        self.total_execution_time = 0.0
        self.last_execution_time = 0.0
        self.execution_count = 0
        self.violation_count = 0

    def record_execution(self, execution_time):

        self.last_execution_time = execution_time
        self.total_execution_time += execution_time
        self.execution_count += 1

        if execution_time > self.maximum_allowed_time:
            self.violation_count += 1

            print(
                f"DEADLINE VIOLATION: Execution time "
                f"{execution_time:.3f} ms exceeds limit "
                f"{self.maximum_allowed_time:.3f} ms"
            )
        else:
            print(
                f"Execution completed within limit: "
                f"{execution_time:.3f} ms"
            )

    def get_average_time(self):

        if self.execution_count == 0:
            return 0.0

        return self.total_execution_time / self.execution_count


class ECUTaskExecutionMonitor:

    def __init__(self):
        self.tasks = {}

    def register_task(self, task_name, maximum_allowed_time):

        if maximum_allowed_time <= 0:
            print("Invalid execution-time limit")
            return

        if task_name in self.tasks:
            print(f"Task already registered: {task_name}")
            return

        self.tasks[task_name] = TaskStatistics(
            maximum_allowed_time
        )

        print(f"Registered task: {task_name}")

    def execute_task(self, task_name, operation):

        if task_name not in self.tasks:
            print(f"Unknown task: {task_name}")
            return

        start_time = time.perf_counter()

        operation()

        end_time = time.perf_counter()

        execution_time = (end_time - start_time) * 1000

        self.tasks[task_name].record_execution(
            execution_time
        )

    def display_statistics(self):

        print("\n===== ECU TASK STATISTICS =====")

        for task_name, stats in self.tasks.items():

            print(f"\nTask: {task_name}")
            print("Execution count:", stats.execution_count)

            print(
                f"Last execution time: "
                f"{stats.last_execution_time:.3f} ms"
            )

            print(
                f"Average execution time: "
                f"{stats.get_average_time():.3f} ms"
            )

            print(
                f"Maximum allowed time: "
                f"{stats.maximum_allowed_time:.3f} ms"
            )

            print(
                "Deadline violations:",
                stats.violation_count
            )


def sensor_operation():
    result = sum(range(100000))


def communication_operation():
    result = sum(range(200000))


def diagnostic_operation():
    result = sum(range(150000))


def main():

    monitor = ECUTaskExecutionMonitor()

    monitor.register_task("SensorTask", 10.0)
    monitor.register_task("CommunicationTask", 20.0)
    monitor.register_task("DiagnosticTask", 15.0)

    print("\n===== TASK EXECUTION =====")

    monitor.execute_task("SensorTask", sensor_operation)

    monitor.execute_task(
        "CommunicationTask",
        communication_operation
    )

    monitor.execute_task(
        "DiagnosticTask",
        diagnostic_operation
    )

    monitor.display_statistics()


if __name__ == "__main__":
    main()