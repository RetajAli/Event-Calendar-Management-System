# Event Calendar Management System

## Overview

The Event Calendar Management System is a C++ console application designed to help users organize and manage their daily schedules efficiently.

The system allows users to add events, delete events, view all scheduled events, display today's agenda, receive reminders for upcoming events, and detect scheduling conflicts automatically.

The project demonstrates the practical implementation of Binary Search Trees (BSTs) in solving real-world scheduling and event management problems.

---

## Project Objectives

* Manage daily events efficiently.
* Store events in chronological order.
* Detect event conflicts automatically.
* Display upcoming reminders.
* Provide a simple menu-driven user interface.
* Demonstrate the practical use of Binary Search Trees.

---

## Features

### Event Management

* Add new events.
* Delete existing events.
* View all scheduled events.

### Daily Agenda

* Display events scheduled for the current day.

### Reminder System

* Show events occurring within the next 30 minutes.

### Conflict Detection

* Prevent overlapping event schedules.
* Notify users about conflicting events.

### Current Time Display

* Display the current system date and time.

---

## Data Structure Used

### Binary Search Tree (BST)

Each event is stored as a node in a Binary Search Tree ordered by event date and time.

Benefits:

* Efficient insertion
* Efficient deletion
* Efficient searching
* Chronological event organization

Average Complexity:

* Insert: O(log n)
* Search: O(log n)
* Delete: O(log n)

---

## System Components

### DateTime

Handles date and time operations, formatting, comparison, and reminder calculations.

### Event

Represents a calendar event including title, description, date, and duration.

### EventNode

Represents a node within the Binary Search Tree.

### EventCalendar

Implements BST operations and manages all calendar functionalities.

---

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* Binary Search Trees (BST)
* Date and Time Libraries

---

## Repository Structure

* Documentation
* Source Code
* Screenshots

---

## Learning Outcomes

* Binary Search Tree Implementation
* Event Scheduling Algorithms
* Conflict Detection Logic
* Date and Time Handling in C++
* Object-Oriented Programming
* Menu-Driven Application Development

---

## Future Improvements

* File Storage Support
* Event Persistence
* Recurring Events
* Graphical User Interface (GUI)
* Event Notifications
* Calendar Export Features
