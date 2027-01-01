#include "pch.h"
#include "Dijkstra.h"

#include <iomanip> // std::setw: https://en.cppreference.com/w/cpp/io/manip/setw
#include <fstream>
#include <iostream>
#include <climits> // INT_MAX: https://en.cppreference.com/w/cpp/types/climits.html
#include <stdexcept>

// Constructor: Dijkstra uses the existing map without owning it
Dijkstra::Dijkstra(const CollegeMap& college_map) : map(&college_map), distance(0), processed_node(0), parent(0), number_of_nodes(0), starting_node(-1), valid_result(false){}



// Release the dynamicallocated arrays
Dijkstra::~Dijkstra(){
    release_arrays();
}



// Reset information & delete owkring arrays
void Dijkstra::release_arrays(){
    delete[] distance;
    delete[] processed_node;
    delete[] parent;

    distance = 0;
    processed_node = 0;
    parent = 0;
    number_of_nodes = 0;
    starting_node = -1;
    valid_result = false;
}



// Calculate shortest routes from the chosen starting node
bool Dijkstra::run(int start){

	// Reset previous results
    release_arrays();


    // Check; Is map loaded and starting node valid
    if (!map->is_loaded()) return false;

    int n = map->get_node_count();
    if (start < 0 || start >= n) return false;


    try{
        // Allocate memory for working arrays
        distance = new int[n];
        processed_node = new bool[n];
        parent = new int[n];
    }
    

    // Catch all
    catch (...){ 
        release_arrays();
        return false;
    }

    
    number_of_nodes = n;
    starting_node = start;


    // Initialise distances, processed nodes and parent nodes
    for (int i = 0; i < n; i++){
        distance[i] = INT_MAX;
        processed_node[i] = false;
        parent[i] = -1;
    }


    distance[start] = 0;


	// Find the shortest route to each node
    for (int step = 0; step < n; step++){
        int shortest_distance = INT_MAX;
		int current_node = -1;          // No valid node found yet

        for (int i = 0; i < n; i++){
            if (!processed_node[i] && distance[i] < shortest_distance){
                shortest_distance = distance[i];
                current_node = i;
            }
        }


        // Stop if the remaining nodes cannot be reached
        if (current_node == -1) break;
        processed_node[current_node] = true;


        // Check the connections from the current node
        for (int next_node = 0; next_node < n; next_node++){
            int weight = map->get_node_weight(current_node, next_node);


			// Ignore already processed nodes, unreachable nodes and avoid overflow
            if (!processed_node[next_node] && weight > 0 && weight <= INT_MAX - distance[current_node]){
                int candidate = distance[current_node] + weight;

                // Update the distance if a shorter route is found
                if (candidate < distance[next_node]){
                    distance[next_node] = candidate;
                    parent[next_node] = current_node;
                }
            }
        }
    }

    valid_result = true;
    return true;
}



// Check whether valid route results are available
bool Dijkstra::has_result() const{
    return valid_result;
}


// Check whether the destination is valid
bool Dijkstra::valid_destination(int destination) const{
    return valid_result && destination >= 0 && destination < number_of_nodes;
}


// Check whether the destination can be reached
bool Dijkstra::reachable(int destination) const
{
    return valid_destination(destination) &&
        distance[destination] != INT_MAX;
}


// Return the shortest distance to a destination
int Dijkstra::get_distance(int destination) const{
    
	// Check; Destination is valid and reachable
    if (!valid_destination(destination)){
        throw std::out_of_range("Invalid destination or no results available");
    }

    if (!reachable(destination)){
        throw std::runtime_error("Destination cant be reached");
    }

    return distance[destination];
}



// Print the route by following the parent nodes
void Dijkstra::print_route(std::ostream& stream, int destination) const{
    if (destination == starting_node){
        stream << starting_node;
        return;
    }

    if (parent[destination] != -1){
        print_route(stream, parent[destination]);
        stream << " -> " << destination;
    }
}



// Display the shortest route to one destination
void Dijkstra::display_destination(std::ostream& stream, int destination) const{
    
	// Check; Destination is valid and reachable
    if (!valid_destination(destination)){
        stream << "Invalid destination or no results available.\n";
        return;
    }

    stream << starting_node << " -> " << destination << ": ";

    if (!reachable(destination)){
        stream << "unreachable\n";
        return;
    }

    stream << "distance " << distance[destination] << ", path ";
    print_route(stream, destination);
    stream << '\n';
}



// Display the shortest routes to every destination
void Dijkstra::display_results(std::ostream& stream) const {

    if (!valid_result) {
        stream << "No route results available.\n";
        return;
    }

    stream << "Routes from node " << starting_node << ":\n\n";


    // Display column headings
    stream << std::left << std::setw(15) << "Destination" << std::setw(12) << "Distance" << "Path\n";

    stream << "--------------------------------------------------\n";

    for (int i = 0; i < number_of_nodes; i++) {
        stream << std::left << std::setw(15) << i;

        // Check; destination cannot be reached
        if (!reachable(i)) {
            stream << std::setw(12) << "N/A"
                << "Unreachable\n";
        }
        else {
            stream << std::setw(12) << distance[i];
            print_route(stream, i);
            stream << '\n';
        }
    }
    stream << std::right;
}



// Save the calculated routes to a text file
bool Dijkstra::save_results(const std::string& filename) const{

	// Check; valid results and non-empty filename
    if (!valid_result || filename.empty()) return false;

    std::ofstream stream(filename.c_str());

	// Check; file open failure
    if (!stream) return false;

    display_results(stream);
    stream.flush();

	// Check; file write failure
    return stream.good();
}