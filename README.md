# Employee Salary Ranking System

A console-based Data Structures and Algorithms (DSA) application written in **C** that manages employee records and ranks compensation using **Quick Sort** and **Heap Sort**.

## Project Details
* **Author:** Krish Agrawal
* **RTU Roll Number:** XXXXXXXXXXXXX
* **Institution:** Arya College of Engineering (ACE), Jaipur
* **Department & Section:** Department of Artificial Intelligence — Section I (AI&DS)
* **Language:** C (Standard C11 / MinGW GCC)
* **Core DSA Concepts:** Arrays of Structures, Quick Sort (Lomuto Partitioning), Heap Sort (Binary Min-Heap & Max-Heap)

---

## Features
* **Pre-loaded Dataset:** Initializes with 6 sample employee records for immediate testing and demonstration.
* **Record Management:** Add new employees (`ID`, `Name`, `Department`, `Annual Salary`) with duplicate ID validation.
* **Dual Sorting Engines:**
  * **Quick Sort:** In-place divide-and-conquer ranking in ascending or descending order.
  * **Heap Sort:** Guaranteed $O(n \log n)$ worst-case in-place sorting using a binary heap tree mapped over the array.
* **Top-K Leaderboard:** Extracts and displays the top $K$ highest-paid employees.
* **Employee Lookup:** Searches employee records by ID and reports their current rank position.

---

## Time & Space Complexity Analysis

| Data Structure / Algorithm | Best Case | Average Case | Worst Case | Space Complexity | Role in System |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Array of Structures** | $O(1)$ access | $O(n)$ search | $O(n)$ search | $O(n)$ | Contiguous storage enabling index-based heap mapping (`2*i + 1`) and swapping |
| **Quick Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ | Fast cache-friendly ranking via recursive partitioning |
| **Heap Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(1)$ | Consistent $O(n \log n)$ ranking and Top-K extraction without extra memory |

---

## Project Structure

```text
employrr/
├── employee_salary_ranking.c   # Complete C source code
└── README.md                   # Project documentation
