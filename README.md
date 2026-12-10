# Thesis Supervision Meeting Scheduler

A console-based C++ application for **College Administration** that schedules thesis supervision meetings between research scholars and faculty supervisors using Object-Oriented Programming concepts.

## Problem Statement
Scheduling thesis meetings manually often leads to double-bookings and missed agenda updates. This program matches the private weekly availability of a `Supervisor` and a `Scholar` to propose the earliest common slot, tracks the scholar's thesis agenda status, prevents scheduling clashes using exceptions, and displays the full schedule in chronological order.

## OOP Concepts Used
* **Classes & Objects:** `Supervisor`, `Scholar`, `Meeting`, `Scheduler`, and `ClashException`.
* **Constructors:** Used to initialize participant details, default availability grids (`5 days x 4 slots`), and meeting records.
* **Friend Function:** `proposeMeeting(const Supervisor&, const Scholar&)` accesses the private `availability` arrays of both classes to find a common free slot.
* **Operator Overloading:**
  * `==` checks whether two meetings clash (same day, same time slot, and same supervisor or scholar).
  * `<` compares meetings chronologically by day and time slot for sorting.
* **Array of Objects:** `Scheduler` stores up to 20 `Meeting` objects in a fixed-size array (`Meeting meetings[20]`).
* **Exception Handling:** Custom `ClashException` (inheriting from `std::exception`) handles double-booking clashes, while `std::runtime_error` handles unavailable slots and full-schedule limits.

## Features
1. **Propose & Schedule a Meeting:** Select a supervisor, enter scholar details, thesis topic, agenda status, and weekly availability to automatically find and book a matching slot.
2. **Clash Exception Demo:** Built-in demonstration showing how booking two scholars into the same supervisor slot triggers `ClashException`.
3. **Sorted Schedule View:** Sorts all booked meetings chronologically using the overloaded `<` operator and prints them with thesis topics and agenda statuses.

## Pre-Set Supervisor Availability
* **Dr. Sharma (Computer Science):** Monday 11:00 AM (`0, 1`), Wednesday 10:00 AM (`2, 0`), Friday 02:00 PM (`4, 2`)
* **Dr. Verma (Data Science):** Tuesday 03:00 PM (`1, 3`), Wednesday 10:00 AM (`2, 0`)

## How to Compile and Run
Make sure you have a C++ compiler (`g++`) installed.

```bash
g++ main.cpp -o scheduler
./scheduler