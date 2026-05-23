# Simple To-Do List Manager

## Overview
This software is a simple console-based To-Do List Manager written in C++. It allows users to keep track of their daily activities by adding regular tasks and urgent tasks with specific deadlines. Users can view their full list of tasks and mark specific items as completed.

The program was built using Object-Oriented Programming (OOP) principles. It includes an abstract base class `Task` and two derived classes: `RegularTask` and `UrgentTask`. It demonstrates the use of polymorphism through virtual functions, dynamic memory allocation using the `new` and `delete` operators, and stores data using the C++ Standard Template Library (STL) `vector`.

[Software Demo Video](https://youtu.be/-zNg0t5bWWE)

## Development Environment
* **Programming Language:** C++
* **IDE/Editor:** Visual Studio Code
* **Key Libraries:** 
  * `<iostream>` for terminal input and output.
  * `<vector>` for managing the list of task pointers.
  * `<string>` for text variable manipulation.

## Useful Websites
* [C++ Documentation (cplusplus.com)](https://cplusplus.com/)
* [Learn C++ - Vectors and Dynamic Memory](https://www.learncpp.com/)

## Future Work
* **Data Saving:** Add file input/output to save tasks to a text file so they are not lost when the program closes.
* **Task Deletion:** Implement a feature to completely remove a task from the list, shrinking the vector.
* **Sorting:** Add a function to sort tasks so that urgent tasks always appear at the top of the list.