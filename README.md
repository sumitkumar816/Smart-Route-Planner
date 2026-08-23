# Smart Route Planner

A C++ based route planning application that uses Graphs and Dijkstra's Algorithm to find the shortest path between two locations.

## Features

* Add new locations
* Add two-way roads with distances
* Display available locations and road map
* Find the shortest route between two locations
* Calculate the total shortest distance
* Reconstruct and display the complete shortest path
* Save the road map to a file
* Menu-driven console interface

## How It Works

The road network is represented as a weighted undirected graph where locations are vertices, roads are edges, and distances are edge weights.

```cpp
unordered_map<string, vector<pair<string, int>>> adjList;
```

Dijkstra's Algorithm is used with a min-priority queue to efficiently find the shortest path between two locations.

## Technologies Used

* C++
* Object-Oriented Programming
* Graph Data Structure
* Dijkstra's Algorithm
* Priority Queue
* STL
* File Handling

## Project Structure

* **Graph** — Manages locations, roads, graph operations, and shortest path calculation.
* **RoutePlanner** — Handles the menu-driven application and user interaction.

## Complexity

* **Time Complexity:** `O((V + E) log V)`
* **Space Complexity:** `O(V + E)`

Where `V` is the number of locations and `E` is the number of roads.

## How to Run

```bash
g++ main.cpp -o route_planner
```

**Windows:**

```bash
route_planner.exe
```

**Linux/macOS:**

```bash
./route_planner
```
## Project Demo

![Smart Route Planner Demo](assets/demo.png)

## Future Improvements

* Support one-way roads
* Add travel time and traffic conditions
* Support multiple route options
* Implement A* Algorithm for larger maps

## Author

**Sumit Kumar**

[GitHub](https://github.com/sumitkumar816)
