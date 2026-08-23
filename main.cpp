#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <fstream>

using namespace std;

const int INF = 1e9;

class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adjList;

    string normalize(const string& city) const {
        string result = city;

        transform(result.begin(), result.end(), result.begin(),
                  [](unsigned char c) {
                      return tolower(c);
                  });

        return result;
    }

public:
    bool cityExists(const string& city) const {
        return adjList.find(normalize(city)) != adjList.end();
    }

    void addLocation(const string& city) {
        string location = normalize(city);

        if (!cityExists(location)) {
            adjList[location] = {};
            cout << "Location added successfully.\n";
        } else {
            cout << "Location already exists.\n";
        }
    }

    bool roadExists(const string& source, const string& destination) const {
        auto it = adjList.find(source);

        if (it == adjList.end())
            return false;

        for (const auto& road : it->second) {
            if (road.first == destination)
                return true;
        }

        return false;
    }

    void addRoad(string source, string destination, int distance) {
        source = normalize(source);
        destination = normalize(destination);

        if (source == destination) {
            cout << "Source and destination cannot be the same.\n";
            return;
        }

        if (distance <= 0) {
            cout << "Distance must be positive.\n";
            return;
        }

        if (!cityExists(source))
            adjList[source] = {};

        if (!cityExists(destination))
            adjList[destination] = {};

        if (roadExists(source, destination)) {
            cout << "Road already exists.\n";
            return;
        }

        adjList[source].push_back({destination, distance});
        adjList[destination].push_back({source, distance});

        cout << "Road added successfully.\n";
    }

    bool loadFromFile(const string& filename) {
        ifstream file(filename);

        if (!file) {
            cout << "Error: Could not open " << filename << endl;
            return false;
        }

        string source, destination;
        int distance;
        int roadsLoaded = 0;

        while (file >> source >> destination >> distance) {
            source = normalize(source);
            destination = normalize(destination);

            if (distance <= 0 || source == destination)
                continue;

            if (!roadExists(source, destination)) {
                adjList[source].push_back({destination, distance});
                adjList[destination].push_back({source, distance});
                roadsLoaded++;
            }
        }

        cout << "Map loaded successfully.\n";
        cout << "Cities: " << adjList.size() << endl;
        cout << "Roads: " << roadsLoaded << endl;

        return true;
    }

    void showLocations() const {
        vector<string> cities;

        for (const auto& location : adjList)
            cities.push_back(location.first);

        sort(cities.begin(), cities.end());

        cout << "\n===== AVAILABLE LOCATIONS =====\n";

        for (int i = 0; i < cities.size(); i++)
            cout << i + 1 << ". " << cities[i] << endl;

        cout << "\nTotal Locations: " << cities.size() << endl;
    }

    void showMap() const {
        if (adjList.empty()) {
            cout << "Map is empty.\n";
            return;
        }

        vector<string> cities;

        for (const auto& location : adjList)
            cities.push_back(location.first);

        sort(cities.begin(), cities.end());

        cout << "\n===== ROAD MAP =====\n";

        for (const string& city : cities) {
            cout << city << " -> ";

            for (const auto& road : adjList.at(city))
                cout << road.first << " (" << road.second << " km), ";

            cout << endl;
        }
    }

    void findShortestPath(string source, string destination) {
        source = normalize(source);
        destination = normalize(destination);

        if (!cityExists(source)) {
            cout << "Source city not found.\n";
            return;
        }

        if (!cityExists(destination)) {
            cout << "Destination city not found.\n";
            return;
        }

        if (source == destination) {
            cout << "\nSource and destination are the same.\n";
            cout << "Total Distance: 0 km\n";
            return;
        }

        unordered_map<string, int> distance;
        unordered_map<string, string> parent;

        for (const auto& location : adjList)
            distance[location.first] = INF;

        distance[source] = 0;

        priority_queue<
            pair<int, string>,
            vector<pair<int, string>>,
            greater<pair<int, string>>
        > pq;

        pq.push({0, source});

        // Dijkstra's Algorithm
        while (!pq.empty()) {
            auto current = pq.top();
            pq.pop();

            int currentDistance = current.first;
            string currentCity = current.second;

            // Same city can appear multiple times; skip old entry
            if (currentDistance > distance[currentCity])
                continue;

            // Once destination is finalized, no further search is needed
            if (currentCity == destination)
                break;

            for (const auto& road : adjList[currentCity]) {
                string neighbor = road.first;
                int roadDistance = road.second;
                int newDistance = currentDistance + roadDistance;

                // Relax the edge if a shorter route is found
                if (newDistance < distance[neighbor]) {
                    distance[neighbor] = newDistance;
                    parent[neighbor] = currentCity;
                    pq.push({newDistance, neighbor});
                }
            }
        }

        if (distance[destination] == INF) {
            cout << "No route found.\n";
            return;
        }

        // Reconstruct path using the parent map
        vector<string> path;
        string current = destination;

        while (current != source) {
            path.push_back(current);
            current = parent[current];
        }

        path.push_back(source);
        reverse(path.begin(), path.end());

        cout << "\n===== SHORTEST ROUTE =====\n\n";

        for (int i = 0; i < path.size(); i++) {
            cout << path[i];

            if (i != path.size() - 1)
                cout << " -> ";
        }

        cout << "\n\nTotal Distance: " << distance[destination] << " km\n";
    }
};

class RoutePlanner {
private:
    Graph cityMap;

public:
    void run() {
        if (!cityMap.loadFromFile("chhattisgarh_map.txt")) {
            cout << "\nProgram cannot continue without map data.\n";
            return;
        }

        int choice;

        do {
            cout << "\n================================\n";
            cout << "   SMART ROUTE PLANNER\n";
            cout << "================================\n";
            cout << "1. Show All Locations\n";
            cout << "2. Show Road Map\n";
            cout << "3. Find Shortest Route\n";
            cout << "4. Add New Location\n";
            cout << "5. Add New Road\n";
            cout << "6. Exit\n";
            cout << "\nEnter your choice: ";
            cin >> choice;

            string source, destination, location;
            int distance;

            switch (choice) {
                case 1:
                    cityMap.showLocations();
                    break;

                case 2:
                    cityMap.showMap();
                    break;

                case 3:
                    cout << "Enter source city: ";
                    cin >> source;
                    cout << "Enter destination city: ";
                    cin >> destination;
                    cityMap.findShortestPath(source, destination);
                    break;

                case 4:
                    cout << "Enter city name: ";
                    cin >> location;
                    cityMap.addLocation(location);
                    break;

                case 5:
                    cout << "Enter source city: ";
                    cin >> source;
                    cout << "Enter destination city: ";
                    cin >> destination;
                    cout << "Enter road distance in km: ";
                    cin >> distance;
                    cityMap.addRoad(source, destination, distance);
                    break;

                case 6:
                    cout << "\nThank you for using Smart Route Planner!\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }

        } while (choice != 6);
    }
};

int main() {
    RoutePlanner planner;
    planner.run();

    return 0;
}